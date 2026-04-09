# tests/conftest.py
import pytest
from canteen.models import Visitor, Dish, Table, Chair, Order, Menu, Kitchen
from canteen.staff import Chef, Cashier, Cleaner
from canteen.system import Canteen
from canteen.exceptions import *

@pytest.fixture(autouse=True)
def reset_visitor_counter():
    Visitor._id_counter = 1

@pytest.fixture
def sample_dish():
    return Dish("Борщ", 250, 4.5)

@pytest.fixture
def sample_order():
    return Order()

@pytest.fixture
def sample_chair():
    return Chair("1-1")

@pytest.fixture
def sample_table():
    return Table(1, chairs_count=2)

@pytest.fixture
def sample_visitor():
    return Visitor("Иван", is_student=False, cash=100.0)

@pytest.fixture
def sample_student_visitor():
    return Visitor("Мария", is_student=True, cash=50.0)

@pytest.fixture
def sample_menu():
    menu = Menu()
    menu.add_dish(Dish("Борщ", 250, 4.5))
    menu.add_dish(Dish("Чай", 200, 1.5))
    return menu

@pytest.fixture
def sample_kitchen():
    kitchen = Kitchen()
    kitchen.add_dish(Dish("Борщ", 250, 4.5), 3)
    kitchen.add_dish(Dish("Чай", 200, 1.5), 5)
    return kitchen

@pytest.fixture
def sample_chef():
    return Chef("Владислав", 101)

@pytest.fixture
def sample_cashier():
    return Cashier("Дарья", 102)

@pytest.fixture
def sample_cleaner():
    return Cleaner("Илья", 103)

@pytest.fixture
def sample_canteen():
    canteen = Canteen()
    canteen.add_table(Table(1, 2))
    canteen.add_table(Table(2, 2))
    canteen.add_staff(Chef("Повар", 101))
    canteen.add_staff(Cashier("Кассир", 102))
    canteen.add_staff(Cleaner("Уборщик", 103))
    canteen.menu.add_dish(Dish("Борщ", 250, 4.5))
    canteen.menu.add_dish(Dish("Чай", 200, 1.5))
    canteen.kitchen.add_dish(Dish("Борщ", 250, 4.5), 2)
    canteen.kitchen.add_dish(Dish("Чай", 200, 1.5), 3)
    return canteen