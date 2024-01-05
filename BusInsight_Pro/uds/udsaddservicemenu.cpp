#include "udsaddservicemenu.h"

/// @date: 2023.08.30 change by name
/// @brief:

const bool serviceState[] = {
    true,    // "$10 - Diagnostic Session Control",
    true,    // "$11 - ECU Reset",
    true,    // "$27 - Security Access",
    true,    // "$28 - Communication Control",
    true,   // "$3E - Tester Present",
    true,   // "$83 - Access Timing Parameter",
    true,   // "$84 - Secured Data Transmission",
    true,   // "$85 - Control DTC Setting",
    true,   // "$86 - Response On Event",
    true,   // "$87 - Link Control",
    false,
    // 9 separater
    true,    // "$22 - Read Data By Identifier",
    true,    // "$23 - Read Memory By Address",
    true,    // "$24 - Read Scaling Data By Identifier",
    true,    // "$2A - Read Data By Periodic Identifier",
    true,    // "$2C - Dynamically Define Data Identifier",
    true,    // "$2E - Write Data By Identifier",
    true,    // "$3D - Write Memory By Address",
    false,
    // 16 separater
    true,   // "$14 - Clear Diagnostic Information",
    true,   // "$19 - Read DTC Information",
    false,
    // 18 separater
    true,   // "$2F - Input/Output Control By Identifier",
    false,
    // 19 separater
    true,   // "$31 - Routine Control",
    false,
    // 20 separater
    true,   // "$34 - Request Download",
    true,   // "$35 - Request Upload",
    true,   // "$36 - Transfer Data",
    true,   // "$37 - Request Transfer Exit",
    false,
    // 24 separater
    true,
    true,   // "@FB - Write Data By Identifier Function Block",
    true,   // "@FC - Security Access Function Block",
    true,   // "@FD - Request Download Function Block",
    false,

    true,   // "$FE - Delay",
    false,

    true,// "$FF - Customized Service"
};

UdsAddServiceMenu::UdsAddServiceMenu(QWidget *parent) : QMenu(parent)
{
    initMenu();
}

void UdsAddServiceMenu::initMenu()
{
    for (int i = 0; i < UDS_SERVICE_NUM; i++) {
        if (!Uds_Names[i].isEmpty()) {
            m_actions.append(new QAction(Uds_Names[i], this));
            m_actions.last()->setEnabled(true);
            this->addAction(m_actions.last());
        } else {
            this->addSeparator();
        }
    }
}
