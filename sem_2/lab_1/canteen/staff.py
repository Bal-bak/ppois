from canteen.models import Person, Table, Visitor, Dish, Kitchen
from canteen.exceptions import *

class Staff(Person):
    def __init__(self, name: str, staff_id: int):
        super().__init__(name)
        self._staff_id = staff_id
        
    @property
    def staff_id(self): return self._staff_id

    def __str__(self):
        return f"ID: {self._staff_id:<4} | {type(self).__name__:<8}: {self._name}"

class Cleaner(Staff):
    def __init__(self, name, staff_id):
        super().__init__(name, staff_id)

    def clean_table(self, table: Table) -> bool:
        is_occupied = any(not chair.is_free for chair in table.chairs)
        if table.is_dirty and not is_occupied:
            table.clean()
            return True
        return False

    def clean_all_dirty_tables(self, tables: list[Table]) -> int:
        cleaned_count = 0
        for table in tables:
            if self.clean_table(table):
                cleaned_count += 1
        return cleaned_count

class Cashier(Staff):
    STUD_DISCOUNT = 20
    def __init__(self, name: str, staff_id: int):
        super().__init__(name, staff_id)

    def process_payment(self, visitor: Visitor) -> float:
        order = visitor.current_order
        if order is None:
            raise NoOrderError("У посетителя нет заказа.")
        if order.is_paid:
            raise OrderAlreadyPaidError("Этот заказ уже оплачен.")
        total = order.price
        if visitor.is_student:
            total = total * ( 1 - self.STUD_DISCOUNT / 100)
        visitor.pay_for_order(total) 
        order.pay()
        return total

class Chef(Staff):
    BATCH_SIZE = 6

    def __init__(self, name: str, staff_id: int):
        super().__init__(name, staff_id)

    def cook(self, kitchen: Kitchen, dish: Dish, quantity: int) -> None:
        if quantity <= 0:
            raise ChefError("Нельзя приготовить 0 или меньше порций.")
        kitchen.add_dish(dish, quantity)
    
    def prepare_and_serve(self, kitchen: Kitchen, dish: Dish) -> None:
        if kitchen.get_quantity(dish) == 0:
            self.cook(kitchen, dish, self.BATCH_SIZE) 
        kitchen.take_dish(dish)