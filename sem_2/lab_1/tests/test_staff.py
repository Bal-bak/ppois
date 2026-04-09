# tests/test_staff.py
import pytest
from canteen.models import Visitor, Table, Dish, Kitchen, Order
from canteen.staff import Chef, Cashier, Cleaner
from canteen.exceptions import NoOrderError, OrderAlreadyPaidError, ChefError

class TestCleaner:
    def test_clean_table_success(self, sample_cleaner):
        table = Table(1, 2)
        table.mark_dirty()
        assert sample_cleaner.clean_table(table) is True
        assert not table.is_dirty


    def test_clean_all_dirty_tables(self, sample_cleaner):
        t1 = Table(1, 2)
        t2 = Table(2, 2)
        t1.mark_dirty()
        t2.mark_dirty()
        cleaned = sample_cleaner.clean_all_dirty_tables([t1, t2])
        assert cleaned == 2


class TestCashier:
    def test_process_payment_regular(self, sample_cashier, sample_visitor, sample_dish):
        order = Order()
        order.add_dish(sample_dish)
        sample_visitor.current_order = order
        sample_cashier.process_payment(sample_visitor)
        assert order.is_paid


class TestChef:
    def test_cook_adds_dish_to_kitchen(self, sample_chef, sample_dish):
        kitchen = Kitchen()
        sample_chef.cook(kitchen, sample_dish, 3)
        assert kitchen.get_quantity(sample_dish) == 3


    def test_prepare_and_serve_when_available(self, sample_chef, sample_dish):
        kitchen = Kitchen()
        kitchen.add_dish(sample_dish, 2)
        sample_chef.prepare_and_serve(kitchen, sample_dish)
        assert kitchen.get_quantity(sample_dish) == 1

   