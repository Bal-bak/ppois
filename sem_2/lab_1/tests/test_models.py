# tests/test_models.py
import pytest
from canteen.models import Dish, Order, Chair, Table, Visitor, Menu, Kitchen
from canteen.exceptions import CanteenError, OrderAlreadyPaidError, TableError, DishNotFoundError, OutOfStockError, InsufficientFundsError

class TestDish:
    def test_create_valid_dish(self):
        dish = Dish("Борщ", 250, 4.5)
        assert dish.name == "Борщ"
        assert dish.weight == 250
        assert dish.price == 4.5

    
    def test_create_dish_invalid_price_raises(self):
        with pytest.raises(CanteenError, match="Цена не может быть отрицательной"):
            Dish("Суп", 200, -1.0)

    
class TestOrder:
    def test_create_empty_order(self):
        order = Order()
        assert order.dishes == []
        assert not order.is_paid
        assert order.price == 0.0


    def test_add_dish_to_order(self, sample_dish):
        order = Order()
        order.add_dish(sample_dish)
        assert len(order.dishes) == 1
        assert order.price == 4.5


    def test_pay_order(self):
        order = Order()
        order.pay()
        assert order.is_paid

    
    def test_add_dish_to_paid_order_raises(self, sample_dish):
        order = Order()
        order.pay()
        with pytest.raises(OrderAlreadyPaidError, match="Нельзя добавить блюдо к оплаченому заказу"):
            order.add_dish(sample_dish)


class TestChair:
    def test_chair_initial_state(self, sample_chair):
        assert sample_chair.id == "1-1"
        assert sample_chair.is_free is True


    def test_occupy_chair(self, sample_chair):
        sample_chair.occupy()
        assert not sample_chair.is_free


    def test_free_chair(self, sample_chair):
        sample_chair.occupy()
        sample_chair.free()
        assert sample_chair.is_free

    
    def test_occupy_occupied_chair_raises(self, sample_chair):
        sample_chair.occupy()
        with pytest.raises(TableError, match="Стул 1-1 занят"):
            sample_chair.occupy()


class TestTable:
    def test_create_table(self, sample_table):
        assert sample_table.table_id == 1
        assert not sample_table.is_dirty
        assert len(sample_table.chairs) == 2


    def test_add_chair(self, sample_table):
        new_id = sample_table.add_chair()
        assert new_id == "1-3"
        assert len(sample_table.chairs) == 3


    def test_del_chair(self, sample_table):
        chair_id = sample_table.chairs[0].id
        sample_table.del_chair(chair_id)
        assert len(sample_table.chairs) == 1


    def test_seat_visitor_success(self, sample_table, sample_visitor):
        chair = sample_table.seat_visitor(sample_visitor)
        assert chair in sample_table.chairs
        assert not chair.is_free

  
    def test_mark_dirty_and_clean(self, sample_table):
        sample_table.mark_dirty()
        assert sample_table.is_dirty
        sample_table.clean()
        assert not sample_table.is_dirty


    def test_seat_visitor_dirty_table_raises(self, sample_table, sample_visitor):
        sample_table.mark_dirty()
        with pytest.raises(TableError, match="грязный"):
            sample_table.seat_visitor(sample_visitor)


    def test_get_free_chair(self, sample_table):
        free_chair = sample_table.get_free_chair()
        assert free_chair is not None
        assert free_chair.is_free

    
class TestVisitor:
    def test_create_visitor(self, sample_visitor):
        assert sample_visitor.name == "Иван"
        assert sample_visitor.visitor_id == 1


    def test_sit_at_table(self, sample_visitor, sample_table, sample_chair):
        sample_visitor.sit_at_table(sample_table, sample_chair)
        assert sample_visitor.table == sample_table


    def test_stand_up(self, sample_visitor, sample_table, sample_chair):
        sample_visitor.sit_at_table(sample_table, sample_chair)
        sample_visitor.stand_up()
        assert sample_visitor.table is None


    def test_pay_for_order_sufficient_funds(self, sample_visitor):
        sample_visitor.pay_for_order(30.0)
        assert sample_visitor.cash == 70.0


    def test_current_order_setter(self, sample_visitor, sample_order):
        sample_visitor.current_order = sample_order
        assert sample_visitor.current_order == sample_order


class TestMenu:
    def test_add_dish(self, sample_dish):
        menu = Menu()
        menu.add_dish(sample_dish)
        assert menu.get_dish("Борщ") == sample_dish


    def test_del_dish(self, sample_dish):
        menu = Menu()
        menu.add_dish(sample_dish)
        menu.del_dish("Борщ")
        assert menu.get_dish("Борщ") is None

    
    def test_del_nonexistent_dish_raises(self):
        menu = Menu()
        with pytest.raises(DishNotFoundError, match="Блюдо 'Суп' не найдено в меню"):
            menu.del_dish("Суп")


class TestKitchen:
    def test_add_dish_new(self, sample_dish):
        kitchen = Kitchen()
        kitchen.add_dish(sample_dish, 5)
        assert kitchen.get_quantity(sample_dish) == 5


    def test_take_dish_success(self, sample_dish):
        kitchen = Kitchen()
        kitchen.add_dish(sample_dish, 3)
        kitchen.take_dish(sample_dish)
        assert kitchen.get_quantity(sample_dish) == 2


    def test_take_dish_out_of_stock_raises(self, sample_dish):
        kitchen = Kitchen()
        with pytest.raises(OutOfStockError, match="На кухне нет блюда"):
            kitchen.take_dish(sample_dish)
