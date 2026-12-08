#include "Task.h"

template<typename Func, typename ...Args>
inline Task::Task(Func&& function, Args && ...args)
{
    m_function = [
        function = std::forward<Func>(function),
        ...args = std::forward<Args>(args)
    ]
    () mutable
        {
            std::invoke(function, args...);
        };
}

template<typename Func, typename ...Args>
inline void Task::SetFunction(Func&& function, Args && ...args)
{
    m_function = [
        function = std::forward<Func>(function),
        ...args = std::forward<Args>(args)
    ]
    () mutable
        {
            std::invoke(function, args...);
        };
}