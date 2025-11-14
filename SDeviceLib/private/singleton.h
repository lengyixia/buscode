#ifndef SINGLETON_H
#define SINGLETON_H

template <typename T, typename D = T>
class AppSingleton
{
    friend D;
    //static_assert(std::is_base_of_v<T, D>, "T should be a base type for D");

public:
    static T& instance();

private:
    AppSingleton() = default;
    ~AppSingleton() = default;
    AppSingleton( const AppSingleton& ) = delete;
    AppSingleton& operator=( const AppSingleton& ) = delete;
};

template <typename T, typename D>
T& AppSingleton<T, D>::instance()
{
    static D inst;
    return inst;
}

#endif // SINGLETON_H
