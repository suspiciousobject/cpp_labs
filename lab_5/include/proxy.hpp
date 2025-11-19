/* Proxy object.
 * @file proxy.hpp
 * @date 2018-08-07
 * @author Anonymous
 */

#ifndef __PROXY_HPP__ 
#define __PROXY_HPP__ 

#include <mutex>

// Шаблонный класс ptr_holder. 
// T - тип объекта, который мы храним.
// MutexInjection - тип мьютекса (по умолчанию std::mutex).
template<class T, class MutexInjection = std::mutex>
class ptr_holder
{
public:
    // Конструктор принимает "сырой" указатель на объект и сохраняет его.
    ptr_holder(T* ptr): ptr_(ptr) {}


    // Вложенный класс-прокси. Это "временный шлюз" к нашему объекту.
    // Он наследуется от lock_guard приватно. Это значит, что proxy ЯВЛЯЕТСЯ lock_guard'ом по сути,
    // но не показывает методы lock_guard наружу.
    class proxy: private std::lock_guard<MutexInjection>
    {
    public:
        // Конструктор прокси.
        // 1. Инициализирует базовый lock_guard переданным мьютексом (mtx). В ЭТОТ МОМЕНТ ПРОИСХОДИТ LOCK!
        // 2. Сохраняет указатель ptr.
        proxy(T* ptr, MutexInjection& mtx): std::lock_guard<MutexInjection>(mtx), ptr_(ptr)
        {}

        // Перегрузка оператора стрелочка (->) для прокси.
        // Позволяет обращаться к методам реального объекта T.
        T* operator -> ()
        {
            return ptr_; // Возвращаем сырой указатель
        }

        // Константная версия оператора стрелочка.
        const T* operator -> () const
        {
            return ptr_; // Возвращаем константный сырой указатель
        }

    private:
        T* ptr_; // Хранимый "сырой" указатель, к которому мы даем доступ
    };

    // Перегрузка оператора -> для самого холдера.
    // Когда мы пишем holder->method(), вызывается этот метод.
    // Он const, потому что логически мы не меняем сам холдер (указатель тот же),
    // но нам нужно залочить мьютекс, поэтому мьютекс объявлен как mutable.
    proxy operator -> () const
    {
        // Мы создаем и возвращаем временный объект proxy.
        // В конструкторе proxy мьютекс залочится.
        return proxy(ptr_, mutex_);
    }
    //}

private:
    T* ptr_; // Указатель на защищаемый объект
    // mutable позволяет менять эту переменную даже в const-методах.
    // Это необходимо, так как lock() меняет состояние мьютекса, но логически операция чтения (->) константна.
    mutable MutexInjection mutex_;
};

#endif // __PROXY_HPP__ // Конец защиты заголовка
