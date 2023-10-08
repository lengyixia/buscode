#ifndef APPSINGLETON_H
#define APPSINGLETON_H

template <typename T>
class AppSingleton
{
public:
    static T &instance();

private:
    AppSingleton() = default;
    ~AppSingleton() = default;
    AppSingleton( const AppSingleton& ) = delete;
    AppSingleton& operator=( const AppSingleton& ) = delete;
};

template <typename T>
T &AppSingleton<T>::instance()
{
    static T instance;
    return instance;
}

#endif // APPSINGLETON_H
