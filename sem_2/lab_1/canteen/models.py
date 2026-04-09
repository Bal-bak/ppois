from canteen.exceptions import *
from typing import Optional

class Person:
    def __init__(self, name: str):
        self._name = name
    
    @property
    def name(self): return self._name
       

class Dish:
    def __init__(self, name: str, weight: float, price: float):
        if weight <= 0:
            raise CanteenError("Вес блюда должен быть больше нуля.")
        if price < 0:
            raise CanteenError("Цена не может быть отрицательной.")
        self._name = name
        self._weight = weight
        self._price = price

    @property
    def name(self): return self._name

    @property
    def weight(self): return self._weight

    @property
    def price(self): return self._price

    def __str__(self):
        return f"{self._name:<20} | {self._weight:>4}г | {self._price:>6.2f} BYN"
        

class Order:
    def __init__(self, dishes: list[Dish] = None):
        self._dishes = dishes if dishes is not None else []
        self._is_paid = False

    @property
    def dishes(self): return self._dishes

    @property
    def is_paid(self): return self._is_paid

    def add_dish(self, dish: Dish) -> None:
        if self._is_paid:
            raise OrderAlreadyPaidError("Нельзя добавить блюдо к оплаченому заказу.")
        self._dishes.append(dish)

    def pay(self) -> None:
        if self._is_paid:
            raise OrderAlreadyPaidError("Заказ уже оплачен.")
        self._is_paid = True

    @property
    def price(self):
        return sum(dish.price for dish in self._dishes)
    
    def __str__(self):
        status = "Оплачен" if self._is_paid else "Ожидает оплаты"
        return f"Заказ ({status}): {len(self._dishes)} блюд на сумму {self.price:.2f} BYN"


class Chair:
    def __init__(self, id: str):
        self._id = id
        self._is_free = True

    @property
    def id(self): return self._id

    @property
    def is_free(self): return self._is_free

    def occupy(self) -> None:
        if not self._is_free:
            raise TableError(f"Стул {self._id} занят.")
        self._is_free = False

    def free(self) -> None:
        if self._is_free:
            raise TableError(f"Стул {self._id} уже свободен.")
        self._is_free = True

    def __str__(self):
        status = "свободен" if self._is_free else "занят"
        return f"Стул {self._id} ({status})"


class Table:
    def __init__(self, table_id: int, chairs_count: int = 4,  max_chairs: int = 4):
        self._table_id = table_id
        self._is_dirty = False
        self._chairs = []
        self._max_chairs = max_chairs
        self._last_chairs_number = 0

        for _ in range(chairs_count):
            self.add_chair()

    @property
    def table_id(self): return self._table_id

    @property
    def is_dirty(self): return self._is_dirty

    @property
    def chairs(self): return self._chairs

    def add_chair(self)  -> int:
        if len(self._chairs) >= self._max_chairs:
            raise TableError(f"За столом №{self._table_id} уже {self._max_chairs} стула. Больше не влезет!")
        self._last_chairs_number += 1
        new_id = f"{self._table_id}-{self._last_chairs_number}"
        new_chair = Chair(new_id)
        self._chairs.append(new_chair)
        return new_id
    
    def del_chair(self, chair_id: str) -> None:
        target_chair = next((c for c in self._chairs if c.id == chair_id), None)
        if not target_chair:
            raise TableError(f"Стул {chair_id} не найден.")
        if not target_chair.is_free:
            raise TableError(f"Нельзя убрать стул {chair_id}, на нем сидят!")
    
        self._chairs.remove(target_chair)

    def get_free_chair(self) -> Optional[Chair]:
        for chair in self._chairs:
            if chair.is_free:
                return chair
        return None

    def seat_visitor(self, visitor: 'Visitor') -> Chair:
        if self._is_dirty:
            raise TableError(f"Стол {self._table_id} грязный. Сначала позовите уборщика.")
        
        for chair in self._chairs:
            if chair.is_free:

                visitor.sit_at_table(self, chair)           
                return chair
        raise TableError(f"За столом {self._table_id} нет свободных мест.")

    def mark_dirty(self) -> None:
        self._is_dirty = True

    def clean(self) -> None:
        self._is_dirty = False

    def __str__(self):
        free_count = sum(1 for c in self._chairs if c.is_free)
        status = "ГРЯЗНЫЙ" if self._is_dirty else "чистый"
        return f"Стол №{self._table_id:02d} [{status}] | Места: {free_count}/{len(self._chairs)}"


class Visitor(Person):
    _id_counter = 1

    def __init__(self, name: str, is_student: bool = False, cash: float = 50.0):
        if cash < 0:
            raise InsufficientFundsError("Бюджет не может быть отрицательным.")
        super().__init__(name)
        self._visitor_id = Visitor._id_counter
        Visitor._id_counter += 1
        self._is_student = is_student
        self._cash = cash
        self._current_order = None
        self._chair = None
        self._table = None

    @property
    def is_student(self): return self._is_student

    @property
    def cash(self): return self._cash

    @property
    def chair(self): return self._chair

    @property
    def table(self): return self._table

    @property
    def current_order(self): return self._current_order 

    @property
    def visitor_id(self): return self._visitor_id 

    @current_order.setter
    def current_order(self, order: Order):
        self._current_order = order

    def sit_at_table(self, table: 'Table', chair: 'Chair'):
        if self._chair is not None or self._table is not None:
            raise TableError(f"Посетитель {self.name} уже сидит за столом.")
        chair.occupy()
        self._table = table
        self._chair = chair
    
    def stand_up(self):
        if self._chair is None or self._table is None:
            raise TableError("Посетитель не сидит за столом.")
        self._table.mark_dirty()
        self._chair.free()
        self._chair = None
        self._table = None
        
    def pay_for_order(self, amount: float):
        if self._cash < amount:
            raise InsufficientFundsError(f"Не хватает {amount - self._cash:.2f} BYN.")
        self._cash -= amount 

    def __str__(self):
        table_part = f"Стол №{self._table.table_id}" if self._table else "Стоит в очереди"
        order_part = "Нет заказа"
        if self._current_order:
            order_part = "Заказ оплачен" if self._current_order.is_paid else f"К оплате: {self._current_order.price:.2f} BYN"
    
        return f"[{self._visitor_id:03d}] Посетитель: {self._name:<10} | {table_part:<12} | Бюджет: {self._cash:>6.2f} BYN | {order_part}"


class Menu:
    def __init__(self):
        self._dishes = {}

    @property
    def dishes(self): return self._dishes

    def add_dish(self, dish: Dish):
        self._dishes[dish.name] = dish

    def del_dish(self, name: str):
        if name in self._dishes:
            del self._dishes[name]
        else:
            raise DishNotFoundError(f"Блюдо '{name}' не найдено в меню.")

    def get_dish(self, name: str):
        return self._dishes.get(name)

    def print_menu(self):
        print("\n" + "="*40)
        print(f"{'МЕНЮ СТОЛОВОЙ':^40}")
        print("="*40)
        if not self._dishes:
            print("В меню пока пусто.")
        else:
            for i, dish in enumerate(self._dishes.values(), 1):
                print(f"{i}. {dish}")
        print("="*40)    
        
class Kitchen:
    def __init__(self):
        self._stock: dict[str, int] = {}

    @property
    def stock(self): return self._stock

    def add_dish(self, dish: Dish, quantity: int):
        if dish.name in self._stock:
            self._stock[dish.name] += quantity
        else:
            self._stock[dish.name] = quantity

    def take_dish(self, dish: Dish):
        if self._stock.get(dish.name, 0) <= 0:
           raise OutOfStockError(f"На кухне нет блюда '{dish.name}'")
        self._stock[dish.name] -= 1

    def get_quantity(self, dish: Dish):
        return self._stock.get(dish.name, 0)