# tests/test_system.py
import pytest
from canteen.system import Canteen
from canteen.models import Table, Visitor, Dish
from canteen.staff import Chef, Cashier, Cleaner
from canteen.exceptions import TableError, StaffNotFoundError, OrderNotPaidError

class TestCanteenInitialization:
    def test_create_canteen(self):
        canteen = Canteen()
        assert canteen.menu is not None
        assert canteen.kitchen is not None


class TestCanteenTables:
    def test_add_table(self, sample_canteen):
        sample_canteen.add_table(Table(3, 2))
        assert len(sample_canteen.tables) == 3


    def test_find_table_by_id(self, sample_canteen):
        table = sample_canteen.find_table_by_id(1)
        assert table.table_id == 1


    def test_remove_table_success(self, sample_canteen):
        sample_canteen.add_table(Table(5, 2))
        sample_canteen.remove_table(5)
        assert sample_canteen.find_table_by_id(5) is None


class TestCanteenStaff:
    def test_add_staff_success(self, sample_canteen):
        chef2 = Chef("Повар2", 104)
        sample_canteen.add_staff(chef2)
        assert chef2 in sample_canteen.staff


    def test_get_staff_member_existing(self, sample_canteen):
        chef = sample_canteen.get_staff_member(Chef)
        assert isinstance(chef, Chef)


class TestCanteenVisitors:
    def test_register_visitor(self, sample_canteen):
        visitor = Visitor("Гость", cash=50)
        sample_canteen.register_visitor(visitor)
        assert visitor.visitor_id in sample_canteen.active_visitors


    def test_seat_visitor_success(self, sample_canteen):
        visitor = Visitor("Анна", cash=100)
        sample_canteen.seat_visitor(visitor, 1)
        assert visitor.table.table_id == 1


    def test_remove_visitor_success(self, sample_canteen):
        visitor = Visitor("Анна", cash=100)
        sample_canteen.seat_visitor(visitor, 1)
        vid = visitor.visitor_id
        sample_canteen.remove_visitor(vid)
        assert vid not in sample_canteen.active_visitors


class TestCanteenOrders:
    def test_make_order_success(self, sample_canteen):
        visitor = Visitor("Иван", cash=100)
        sample_canteen.seat_visitor(visitor, 1)
        dish = sample_canteen.make_order(visitor, "Борщ")
        assert dish.name == "Борщ"


    def test_cancel_order_success(self, sample_canteen):
        visitor = Visitor("Иван", cash=100)
        sample_canteen.seat_visitor(visitor, 1)
        sample_canteen.make_order(visitor, "Борщ")
        sample_canteen.cancel_order(visitor)
        assert visitor.current_order is None


    def test_pay_order_success(self, sample_canteen):
        visitor = Visitor("Иван", cash=100)
        sample_canteen.seat_visitor(visitor, 1)
        sample_canteen.make_order(visitor, "Борщ")
        sample_canteen.pay_order(visitor)
        assert visitor.current_order.is_paid
        