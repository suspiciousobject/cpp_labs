/* Custom manipulators.
 * @file
 * @date 2018-08-05
 * @author Anonymous
 */

#ifndef __IOMANIP_HPP__
#define __IOMANIP_HPP__

#include <iostream> 

// endm manipulator
inline std::ostream& endm(std::ostream& os) 
{
    os << "[eol]\n";    // Вызов оператора << для потока os с строкой "[eol]\n"
    return os;          // Возврат ссылки на поток для цепочки операторов
}

// squares manipulator
struct squares_manipulator
{
    template<typename T> 
    friend std::ostream& operator<<(std::ostream& os, const squares_manipulator& manip)
    {
        return os;
    }
};

class squares_wrapper // Объявление класса-обёртки (прокси объект)
{
public:
    squares_wrapper(std::ostream& os) : os_(os) {} // Конструктор, инициализирует ссылку на поток
    
    template<typename T>
    std::ostream& operator<<(const T& value) // Перегрузка оператора <<
    {
        os_ << "[" << value << "]"; // Обрамляет значение в квадратные скобки
        return os_;                 // Возвращает поток
    }
    
private:
    std::ostream& os_; // Ссылка на выходной поток
};

inline squares_wrapper operator<<(std::ostream& os, const squares_manipulator&) // Оператор вывода для манипулятора
{
    return squares_wrapper(os); // Создаёт и возвращает объект-обёртку
}

static squares_manipulator squares; // Создаёт глобальный объект для использования

// add manipulator
struct add_manipulator
{
    template<typename T>
    friend std::ostream& operator<<(std::ostream& os, const add_manipulator& manip)
    {
        return os;
    }
};

class add_wrapper // Объявление класса-обёртки (прокси класс)
{
public:
    add_wrapper(std::ostream& os) : os_(os) {} // Конструктор
    
    template<typename T>
    class add_wrapper_second // Вложенный класс для хранения первого значения
    {
    public:
        add_wrapper_second(std::ostream& os, const T& first) : os_(os), first_(first) {}
        // Конструктор сохраняет поток и первое значение

        template<typename U>
        std::ostream& operator<<(const U& second)
        {
            os_ << (first_ + second); // Выводит сумму первого и второго значения
            return os_;               // Возвращает поток
        }
        
    private:
        std::ostream& os_;  // Ссылка на поток
        T first_;           // Сохранённое первое значение
    };
    
    template<typename T>
    add_wrapper_second<T> operator<<(const T& first) 
    {
        return add_wrapper_second<T>(os_, first); // Создаёт объект с сохранённым первым значением
    }
    
private:
    std::ostream& os_; // Ссылка на поток
};

inline add_wrapper operator<<(std::ostream& os, const add_manipulator&)  // Оператор вывода для манипулятора сложения
{
    return add_wrapper(os); // Создаёт и возвращает обёртку
}

static add_manipulator add; // Глобальный объект для использования

#endif // __IOMANIP_HPP__
