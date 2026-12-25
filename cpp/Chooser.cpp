#include "../include/Chooser.h"

/**
 * Manual chooser constructor, the user must grab results each loop
 * @param chooserName Title of the chooser
 * @param chooserMap Map of options in the chooser to the ints that are sent to simulink
 */
dlib::Chooser::Chooser(std::string chooserName, std::vector<std::pair<std::string, int>> chooserMap)
: tunable_table{chooserName + "/"}
{
    SCOPE_TRACE("Chooser::Chooser");
    InitChooser(chooserMap);
    tunable_table.Publish(chooserName, m_chooser);
}

/**
 * Simulink based constructor, this will automatically send user selections to simulink
 * @param chooserName Title of the chooser
 * @param chooserMap Map of options in the chooser to the ints that are sent to simulink
 * @param simulinkPointer pointer to the simulink U port.
 */
dlib::Chooser::Chooser(std::string chooserName, std::vector<std::pair<std::string, int>> chooserMap, double* simulinkPointer)
: tunable_table{chooserName + "/"}
{
    SCOPE_TRACE("Chooser::Chooser");
    InitChooser(chooserMap);
    chooserSelectedKeyPointer = simulinkPointer;

    m_chooser.OnChange(
        [&](std::string selectionName, double value) -> void {
            *chooserSelectedKeyPointer = value;
        }
    );
    tunable_table.Publish(chooserName, m_chooser);
}

/**
 * Setup chooser graphic in elastic
 * @param chooserName Title of chooser in Elastic
 * @param chooserMap  Map of options in the chooser, and the output int for each
 */
void dlib::Chooser::InitChooser(std::vector<std::pair<std::string, int>> chooserMap)
{
    SCOPE_TRACE("Chooser::InitChooser");
    this->chooserMap = chooserMap;

    if(chooserMap.size() == 0)
        throw std::runtime_error("Chooser Length must be greater than zero");

    m_chooser.AddDefault(chooserMap.at(0).first, chooserMap.at(0).second);

    for(size_t pos = 1; pos < chooserMap.size(); pos++)
        m_chooser.Add(chooserMap.at(pos).first, chooserMap.at(pos).second);
    // m_chooser.PublishTunable(tunable_table);
}