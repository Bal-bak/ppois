from canteen.models import Menu, Kitchen, Table, Visitor, Order
from canteen.staff import Staff, Chef, Cashier, Cleaner
from canteen.exceptions import *
from typing import Optional, Type, TypeVar

class Canteen:
    MAX_TABLES = 10
    MAX_STAFF_PER_ROLE = 3
    T = TypeVar('T', bound = Staff)

    def __init__(self):
        self._menu = Menu()
        self._kitchen = Kitchen()
        self._tables: list[Table] = []
        self._staff: list[Staff] = []
        self._active_visitors: dict[int, Visitor] = {}
        self._balance = 0.0

    @property
    def menu(self): return self._menu

    @property
    def kitchen(self): return self._kitchen

    @property
    def tables(self): return self._tables

    @property
    def staff(self): return self._staff

    @property
    def active_visitors(self): return self._active_visitors

    @property
    def balance(self):
        return self._balance
    
    def add_to_balance(self, amount: float):
        self._balance += amount

    def add_table(self, table: Table) -> None:
        if len(self._tables) >= self.MAX_TABLES:
            raise TableError(f"Нельзя добавить стол. Лимит столов ({self.MAX_TABLES}) исчерпан.")
        self._tables.append(table)

    def add_staff(self, staff: Staff) -> None:
        role_count = sum(1 for s in self._staff if isinstance(s, type(staff)))
        if role_count >= self.MAX_STAFF_PER_ROLE:
            raise StaffNotFoundError(f"Лимит для роли {type(staff).__name__} исчерпан.")
        
        if any(s.staff_id == staff.staff_id for s in self._staff):
            raise CanteenError(f"Сотрудник с ID {staff.staff_id} уже существует.")
        self._staff.append(staff)

    def find_table_by_id(self, table_id: int) -> Optional[Table]:
        for table in self._tables:
            if table.table_id == table_id:
                return table
        return None

    def get_staff_member(self, role_class: Type[T]) -> T:
        for staff in self._staff:
            if isinstance(staff, role_class):
                return staff
        raise StaffNotFoundError(f"Сотрудник на должность {role_class.__name__} не найден.")
    
    def make_order(self, visitor: Visitor, dish_name: str):

        if visitor.current_order is None or visitor.current_order.is_paid:
            visitor.current_order = Order()

        dish = self._menu.get_dish(dish_name)

        if not dish:
            raise DishNotFoundError(f"Блюда '{dish_name}' нет в меню.")
        
        chef = self.get_staff_member(Chef)
        chef.prepare_and_serve(self._kitchen, dish)
        
        visitor.current_order.add_dish(dish)
        return dish
    
    def cancel_order(self, visitor: Visitor) -> None:
        if visitor.current_order and visitor.current_order.is_paid:
            raise OrderAlreadyPaidError("Нельзя отменить уже оплаченный заказ.")
        visitor.current_order = None

    def seat_visitor(self, visitor: Visitor, table_id: int) -> None:
        
        table = self.find_table_by_id(table_id)
        if not table:
            raise TableError(f"Стол №{table_id} не найден.")
        
        table.seat_visitor(visitor)
        self.register_visitor(visitor)

    def pay_order(self, visitor: Visitor) -> None:
        cashier = self.get_staff_member(Cashier)
        amount_paid = cashier.process_payment(visitor) 
        self.add_to_balance(amount_paid)

    def register_visitor(self, visitor: Visitor) -> None:
        self._active_visitors[visitor.visitor_id] = visitor

    def find_visitor(self, visitor_id: int) -> Optional[Visitor]:
        return self._active_visitors.get(visitor_id)

    def remove_visitor(self, visitor_id: int) -> None:
        visitor = self.find_visitor(visitor_id)
        if not visitor:
            return
        
        if visitor.current_order and not visitor.current_order.is_paid:
            if visitor.current_order.price > 0:
                raise OrderNotPaidError(f"Посетитель {visitor_id} не оплатил заказ!")
            
        if visitor.chair is not None:
            visitor.stand_up()

        if visitor_id in self._active_visitors:
            del self._active_visitors[visitor_id]

    def remove_table(self, table_id: int) -> None:
        table = self.find_table_by_id(table_id)
        if not table:
            raise TableError(f"Стол №{table_id} не найден.")
        
        if any(not chair.is_free for chair in table.chairs):
            raise TableError(f"Нельзя убрать стол №{table_id}, за ним сидят посетители!")
        
        self._tables.remove(table)

    def remove_staff(self, staff_id: int) -> None:
        staff_member = next((s for s in self._staff if s.staff_id == staff_id), None)
        if not staff_member:
            raise StaffNotFoundError(f"Сотрудник с ID {staff_id} не найден.")
        
        self._staff.remove(staff_member)

    def list_staff(self):
        return self._staff