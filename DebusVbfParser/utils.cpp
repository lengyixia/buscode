#include "utils.h"

namespace Utils {

bool Base::decimalMode = false;
quint8 Base::linVersion = 0x20;
bool Base::isSaintDevice = false;
QString Base::deviceVersion = "";

namespace Helper {

bool extractParmFromMdiIniName(const QString &input, int *busIndex, int *windowIndex)
{
    QStringList sl = input.split('_');
    if (sl.count() > 0) {
        // The number part of name is formatted as "N@N"
        QString numberPart = sl.at(sl.count() - 1);
        QStringList indexSl = numberPart.split('@');
        if (indexSl.count() == 2) {
            if (busIndex) {
                *busIndex = indexSl.at(0).toInt() - 1;
            }
            if (windowIndex) {
                *windowIndex = indexSl.at(1).toInt() - 1;
            }
            return true;
        }
    }

    return false;
}

} // Helper

}
