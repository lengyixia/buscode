#ifndef PROCESSMANAGER_H
#define PROCESSMANAGER_H

bool launch_DeBusManager(const char *iEnginePath,bool asService);
bool launch_CSCalcKeyServer(const char *exePath,int port,const char* dllPath);

#endif // PROCESSMANAGER_H
