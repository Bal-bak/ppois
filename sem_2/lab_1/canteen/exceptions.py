class CanteenError(Exception):
    pass


class InsufficientFundsError(CanteenError):
    pass


class NoOrderError(CanteenError):
    pass


class OrderAlreadyPaidError(CanteenError):
    pass


class OrderNotPaidError(CanteenError):
    pass


class DishNotFoundError(CanteenError):
    pass


class OutOfStockError(CanteenError):
    pass


class TableError(CanteenError):
    pass


class StaffNotFoundError(CanteenError):
    pass


class ChefError(CanteenError):
    pass
