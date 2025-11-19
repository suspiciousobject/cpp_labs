#ifndef IOMANIP_HPP
#define IOMANIP_HPP

#include <iostream>


// Функция-манипулятор. 
// Вызывается автоматически при: std::cout << endm;
inline std::ostream& endm(std::ostream& os) 
{
    os << "[eol]\n";    // Выводим в поток маркер конца строки и перенос
    return os;          // Возвращаем поток, чтобы цепочка вывода (<<) могла продолжаться
}


// Пустая структура-метка. Нужна только для того, чтобы перегрузка оператора <<
// могла отличить наш манипулятор от других типов данных.
struct squares_tag {};

// Прокси-класс (обертка).
// Этот объект временно создается, когда мы пишем: std::cout << squares
class squares_proxy 
{
public:
    // Конструктор принимает поток (например, cout) и запоминает его.
    // explicit запрещает неявные преобразования типов.
    explicit squares_proxy(std::ostream& os) : os_(os) {}
    
    // Шаблонный оператор вывода. Срабатывает при: (std::cout << squares) << VALUE
    // VALUE попадает сюда как аргумент value.
    template<typename T>
    std::ostream& operator<<(const T& value) 
    {
        os_ << "[" << value << "]"; // Выводим значение, обернутое в скобки, в запомненный поток
        return os_;                 // Возвращаем исходный поток (std::cout), завершая работу прокси
    }
    
private:
    std::ostream& os_; // Ссылка на поток, в который мы будем писать
};

// Оператор, который "ловит" манипулятор squares в потоке.
// Срабатывает при: std::cout << squares
inline squares_proxy operator<<(std::ostream& os, const squares_tag&) 
{
    return squares_proxy(os); // Создаем и возвращаем временный объект-обертку
}

// Глобальный объект-манипулятор.
// inline constexpr гарантирует, что объект будет создан один раз
// и будет доступен во всех файлах, подключивших этот заголовок.
inline constexpr squares_tag squares; 

// Пустая структура-метка для манипулятора сложения.
struct add_tag {};

// Прокси-класс (обертка).
// Срабатывает первым, когда мы пишем: std::cout << add
class add_proxy 
{
public:
    // Конструктор запоминает поток
    explicit add_proxy(std::ostream& os) : os_(os) {}
    
    // Вложенный класс для второго этапа.
    // Он создается, когда мы получаем ПЕРВОЕ слагаемое.
    template<typename T>
    class add_proxy_second 
    {
    public:
        // Конструктор запоминает поток и первое значение
        add_proxy_second(std::ostream& os, const T& first) 
            : os_(os), first_(first) {}

        // Оператор для приема ВТОРОГО слагаемого.
        // Срабатывает при: (... << 5) << 10
        template<typename U>
        std::ostream& operator<<(const U& second)
        {
            os_ << (first_ + second); // Складываем запомненное первое и новое второе, выводим результат
            return os_;               // Возвращаем поток, работа манипулятора завершена
        }
        
    private:
        std::ostream& os_;  // Ссылка на поток
        const T& first_;    // Ссылка (или копия) на первое слагаемое. 
                            // const T& безопасен, так как все происходит в одном выражении (temporary lifetime extension)
    };
    
    // Оператор приема ПЕРВОГО слагаемого.
    // Срабатывает при: (std::cout << add) << 5
    template<typename T>
    add_proxy_second<T> operator<<(const T& first) 
    {
        // Создаем объект второго этапа, передавая ему поток и первое число
        return add_proxy_second<T>(os_, first); 
    }
    
private:
    std::ostream& os_; // Ссылка на поток
};

// Оператор, который "ловит" манипулятор add.
// Срабатывает при: std::cout << add
inline add_proxy operator<<(std::ostream& os, const add_tag&) 
{
    return add_proxy(os); // Возвращаем первый прокси-объект
}

// Глобальный объект-манипулятор add.
inline constexpr add_tag add;

#endif // IOMANIP_HPP
