#ifndef SAVECONFIGINTERFACE_H
#define SAVECONFIGINTERFACE_H


class SaveConfigInterface
{
public:
    explicit SaveConfigInterface();
    virtual void readConfig() = 0;
    virtual void saveConfig() = 0;
    virtual void clearConfig() {};
};

#endif // SAVECONFIGINTERFACE_H
