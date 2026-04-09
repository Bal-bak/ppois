from canteen.system import Canteen
from canteen.models import Dish, Table, Visitor
from canteen.staff import Chef, Cashier, Cleaner
from canteen.exceptions import CanteenError

def _get_int_input(enter: str, min_value: int = None) -> int:
    while True:
        try:
            val = int(input(enter).strip())
            if min_value is not None and val < min_value:
                print(f"Ошибка: число должно быть не меньше {min_value}.")
                continue
            return val
        except ValueError:
            print("Ошибка: введите целое число.")

def _get_float_input(enter: str, min_value: float = None) -> float:
    while True:
        try:
            val = float(input(enter).strip())
            if min_value is not None and val < min_value:
                print(f"Ошибка: число должно быть не меньше {min_value}.")
                continue
            return val
        except ValueError:
            print("Ошибка: введите число.")

def _get_bool_input(enter: str) -> bool:
    while True:
        val = input(enter).strip().lower()
        if val in ('y', 'yes', '1', 'да', 'д'):
            return True
        if val in ('n', 'no', '0', 'нет', 'н'):
            return False
        print("Ошибка: пожалуйста, введите 'y' (да) или 'n' (нет).")

def main():
    canteen = Canteen()
    _init_sample_data(canteen)

    print("=== Система управления столовой ===")
    
    while True:
        print("\n--- ГЛАВНОЕ МЕНЮ ---")
        print("1. Просмотр (Меню, Столы, Персонал, Посетители, Кухня)")
        print("2. Обслуживание (Посадить, Заказ, Оплата, Уход)")
        print("3. Администрирование (Столы, Стулья, Персонал, Блюда)")
        print("0. Выход")

        choice = input("Выберите раздел: ").strip()

        if choice == "1":
            _view_section(canteen)
        elif choice == "2":
            _service_section(canteen)
        elif choice == "3":
            _admin_section(canteen)
        elif choice == "0":
            print("Завершение работы.")
            break
        else:
            print("Неверный ввод. Выберите пункт от 0 до 3.")

def _view_section(canteen: Canteen):
    print("\n[ПРОСМОТР]")
    print("1. Показать меню")
    print("2. Показать состояние столов")
    print("3. Список работающего персонала")
    print("4. Список активных посетителей")
    print("5. Состояние склада кухни")
    print("6. Выручка (Касса)")
    print("0. Назад")
    
    choice = input(">> ").strip()
    if choice == "1":
        canteen.menu.print_menu()       
    elif choice == "2":
        if not canteen.tables:
            print("В столовой пока нет столов.")
            return
        print("\n--- Состояние столов ---")
        for table in canteen.tables:
            print(table)            
    elif choice == "3":
        staff_list = canteen.list_staff()
        if not staff_list:
            print("Персонал не нанят.")
            return
        print("\n--- Персонал столовой ---")
        for s in staff_list:
            print(s)       
    elif choice == "4":
        if not canteen.active_visitors:
            print("В столовой сейчас нет посетителей.")
            return
        print("\n--- Активные посетители ---")
        for visitor in canteen.active_visitors.values():
            print(visitor)
    elif choice == "5":
        if not canteen.kitchen.stock:
            print("Склад кухни пуст.")
            return
        print("\n--- Склад кухни ---")
        for dish_name, quantity in canteen.kitchen.stock.items():
            print(f"Блюдо: {dish_name:<15} | В наличии: {quantity} порц.")
    elif choice == "6":
        print(f"\nТекущий баланс столовой: {canteen.balance:.2f} BYN")
    elif choice == "0":
        return
    else:
        print("Неверная команда.")

def _service_section(canteen: Canteen):
    print("\n[ОБСЛУЖИВАНИЕ]")
    print("1. Посадить посетителя")
    print("2. Сделать заказ")
    print("3. Отменить заказ")
    print("4. Оплатить заказ")
    print("5. Посетитель уходит")
    print("6. Вызвать уборщика (убрать столы)")
    print("0. Назад")
    
    choice = input(">> ").strip()
    if choice == "1":
        _seat_visitor(canteen)
    elif choice == "2":
        _make_order(canteen)
    elif choice == "3":
        _cancel_order(canteen)
    elif choice == "4":
        _pay_order(canteen)
    elif choice == "5":
        _visitor_leaves(canteen)
    elif choice == "6":
        _clean_table(canteen)
    elif choice == "0":
        return
    else:
        print("Неверная команда.")

def _admin_section(canteen: Canteen):
    print("\n[АДМИНИСТРИРОВАНИЕ]")
    print("1. Нанять сотрудника")
    print("2. Уволить сотрудника")
    print("3. Добавить новый стол")
    print("4. Удалить стол")
    print("5. Добавить стул к столу")
    print("6. Убрать стул у стола")
    print("7. Добавить блюдо в меню")
    print("0. Назад")
    
    choice = input(">> ").strip()
    try:
        if choice == "1":
            _hire_staff(canteen)
        elif choice == "2":
            staff_list = canteen.list_staff()
            if not staff_list:
                print("Нет персонала для увольнения.")
                return
            print("Текущий персонал:")
            for s in staff_list:
                print(f" - {s}")
            s_id = _get_int_input("Введите ID сотрудника для увольнения: ")
            canteen.remove_staff(s_id)
            print("Сотрудник уволен.")
            
        elif choice == "3":
            t_id = _get_int_input("Введите номер нового стола: ", 1)
            canteen.add_table(Table(t_id))
            print(f"Стол №{t_id} добавлен.")
            
        elif choice == "4":
            if not canteen.tables:
                print("Нет доступных столов.")
                return
            print(f"Доступные столы: {[t.table_id for t in canteen.tables]}")
            t_id = _get_int_input("Введите номер стола для удаления: ")
            canteen.remove_table(t_id)
            print("Стол удален.")
            
        elif choice == "5":
            if not canteen.tables:
                print("Нет доступных столов.")
                return
            print(f"Доступные столы: {[t.table_id for t in canteen.tables]}")
            t_id = _get_int_input("К какому столу добавить стул?: ")
            table = canteen.find_table_by_id(t_id)
            if table:
                new_id = table.add_chair()
                print(f"Добавлен стул {new_id}.")
            else: 
                print("Стол не найден.")
                
        elif choice == "6":
            if not canteen.tables:
                print("Нет доступных столов.")
                return
            print(f"Доступные столы: {[t.table_id for t in canteen.tables]}")
            t_id = _get_int_input("У какого стола убрать стул?: ")
            table = canteen.find_table_by_id(t_id)
            if table:
                c_ids = [c.id for c in table.chairs]
                if not c_ids:
                    print("У этого стола нет стульев.")
                    return
                print(f"Доступные стулья: {c_ids}")
                c_id = input("Введите ID стула: ").strip()
                table.del_chair(c_id)
                print("Стул удален.")
            else:
                print("Стол не найден.")
                
        elif choice == "7":
            _add_dish_to_menu(canteen)
        elif choice == "0":
            return
        else:
            print("Неверная команда.")
    except CanteenError as e:
        print(f"Ошибка: {e}")

def _init_sample_data(canteen: Canteen) -> None:
    for i in range(1, 3):
        canteen.add_table(Table(i, 2))
    canteen.add_staff(Chef("Владислав Валерьевич", 101))
    canteen.add_staff(Cashier("Дарья Вячеславовна", 102))
    canteen.add_staff(Cleaner("Илья Андреевич", 103))
    canteen.menu.add_dish(Dish("Борщ", 250, 4.50))
    canteen.menu.add_dish(Dish("Пюре с котлетой", 300, 5.5))
    canteen.menu.add_dish(Dish('Салат "Свежесть"', 150, 4.0))
    canteen.menu.add_dish(Dish("Мини-пицца", 185, 3.90))
    canteen.menu.add_dish(Dish("Кекс с какао", 60, 1.35 ))
    canteen.menu.add_dish(Dish("Чай", 250, 1.50))

def _seat_visitor(canteen: Canteen) -> None:
    name = input("Имя посетителя: ").strip()
    if not name:
        print("Имя не может быть пустым.")
        return
    cash = _get_float_input("Наличные (BYN): ", 0.0)
    is_stud = _get_bool_input("Посетитель является студентом? (y - да, n - нет): ")

    print(f"Доступные столы: {[t.table_id for t in canteen.tables]}")
    table_id = _get_int_input("Номер стола: ")
    
    visitor = Visitor(name, is_student=is_stud, cash=cash)
    try:
        canteen.seat_visitor(visitor, table_id)  
        print(f"{name} сел за стол {table_id}.")
    except CanteenError as e:
        print(f"Ошибка: {e}")

def _make_order(canteen: Canteen) -> None:
    if not canteen.active_visitors:
        print("В столовой нет посетителей, чтобы сделать заказ.")
        return
        
    print(f"Активные посетители: {list(canteen.active_visitors.keys())}")
    id = _get_int_input("Номер посетителя: ")
    visitor = canteen.find_visitor(id)
    
    if not visitor:
        print(f"Посетитель №'{id}' не найден за столами.")
        return
        
    canteen.menu.print_menu()
    dish_name = input("Введите точное название блюда: ").strip()
    try:
        dish = canteen.make_order(visitor, dish_name)
        print(f"Блюдо '{dish.name}' успешно добавлено в заказ.")
    except CanteenError as e:
        print(f"Ошибка: {e}")

def _cancel_order(canteen: Canteen) -> None:
    if not canteen.active_visitors:
        print("В столовой нет посетителей, чтобы отменить заказ.")
        return
    
    print(f"Активные посетители: {list(canteen.active_visitors.keys())}")
    id = _get_int_input("Номер посетителя: ")
    visitor = canteen.find_visitor(id)
    
    if not visitor:
        print(f"Посетитель '{id}' не найден за столами.")
        return
    
    try:
        canteen.cancel_order(visitor)
        print(f"Заказ посетителя №{id} успешно отменен.")
    except CanteenError as e:
        print(f"Ошибка: {e}")

def _pay_order(canteen: Canteen) -> None:
    if not canteen.active_visitors:
        print("В столовой нет посетителей.")
        return
        
    print(f"Активные посетители: {list(canteen.active_visitors.keys())}")
    id = _get_int_input("Номер посетителя: ")
    visitor = canteen.find_visitor(id)
    
    if not visitor:
        print(f"Посетитель №'{id}' не найден.")
        return
        
    try:
        canteen.pay_order(visitor)
        print(f"Заказ успешно оплачен. Остаток средств: {visitor.cash:.2f} BYN")
    except CanteenError as e:
        print(f"Ошибка: {e}")

def _visitor_leaves(canteen: Canteen) -> None:
    if not canteen.active_visitors:
        print("В столовой никого нет.")
        return
        
    print(f"Активные посетители: {list(canteen.active_visitors.keys())}")
    id = _get_int_input("Номер посетителя: ")
    
    if not canteen.find_visitor(id):
        print(f"Посетитель №'{id}' не найден.")
        return
        
    try:
        canteen.remove_visitor(id)
        print(f"Посетитель №{id} покинул заведение.")
    except CanteenError as e:
        print(f"Ошибка: {e}") 

def _clean_table(canteen: Canteen) -> None:
    try:
        cleaner = canteen.get_staff_member(Cleaner) 
        print(f"Уборщик {cleaner.name} выходит в зал...")
        count = cleaner.clean_all_dirty_tables(canteen.tables)
        
        if count > 0:
            print(f"Уборка завершена! Число убранных столов: {count}.")
        else:
            print("Все столы и так чистые. Уборщик вернулся в подсобку.")
    except CanteenError as e:
        print(f"Ошибка: {e}")

def _hire_staff(canteen: Canteen):
    print("Доступные должности:\n1. Повар\n2. Кассир\n3. Уборщик")
    role = input("Выберите номер должности: ").strip()
    
    if role not in ("1", "2", "3"):
        print("Неверный тип сотрудника.")
        return

    name = input("Имя сотрудника: ").strip()
    if not name:
        print("Имя не может быть пустым.")
        return
        
    s_id = _get_int_input("Введите уникальный ID: ")
    
    try:
        if role == "1": canteen.add_staff(Chef(name, s_id))
        elif role == "2": canteen.add_staff(Cashier(name, s_id))
        elif role == "3": canteen.add_staff(Cleaner(name, s_id))
        print(f"Сотрудник {name} успешно нанят.")
    except CanteenError as e:
        print(f"Ошибка: {e}")

def _add_dish_to_menu(canteen: Canteen) -> None:
    name = input("Название блюда: ").strip()
    if not name:
        print("Название не может быть пустым.")
        return
        
    w = _get_float_input("Вес (граммы): ", 1.0)
    p = _get_float_input("Цена (BYN): ", 0.0)
    
    canteen.menu.add_dish(Dish(name, w, p))
    print(f"Блюдо '{name}' успешно добавлено в меню.")

if __name__ == "__main__":
    main()