### Почта

## Класс число_полей число_поведений -> Ассоциации:

Address 5 4

Bicycle 0 2

Box 4 2 -> Dimensions

Carrier 1 2 -> DeliveryRoute

Cashier 4 4 -> CashRegister

CashRegister 7 5 -> Date, Receipt

Customer 5 5 -> Date, Address, PassportData

Date 5 4

DeliveryRoute 10 6 -> Address, MailItem, Carrier, Vehicle, Date

Dimensions 3 3

Driver 5 4 -> Date, Vehicle

ElectronicScale 5 4 -> MailItem

Employee 7 5 -> Address

FinanceManager 4 4 -> CashRegister, Customer

FleetManager 1 4 -> Vehicle

FragileParcel 1 2

HRManager 1 4 -> Employee

HumanPoweredVehicle 1 3

Letter 1 2

LogisticsManager 2 3 -> HRManager, FleetManager, DeliveryRoute, MailItem

MailItem 9 6 -> Address, Date

Manager 3 4

MotorVehicle 5 3

OperationsManager 2 4 -> Warehouse, ElectronicScale, MailItem

Parcel 2 3 -> Dimensions

PassportData 8 4 -> Date

Person 5 4 -> PassportData, Address

Postcard 1 2

Postman 4 4 -> DeliveryRoute

PostOffice 12 8 -> Address, FinanceManager, HRManager, OperationsManager, FleetManager, LogisticsManager, DeliveryRoute, MailItem

Postomat 4 3 -> MailItem

Receipt 5 3 -> Date

RegisteredLetter 1 2

Shelf 4 3 -> MailItem

SortingCenter 2 2 -> MailItem

Truck 1 2

Van 2 2

Vehicle 7 5 -> Date

Warehouse 2 4 -> Shelf, MailItem

## Исключение количество_полей количество_методов:

PostOfficeException 1 2

InvalidDataException 0 1

InvalidTrackingNumberException 0 1

ShiftClosedException 0 1

InsufficientFundsException 0 1

NegativePaymentException 0 1

StorageFullException 0 1

OverweightItemException 0 1

ItemNotFoundException 0 1

VehicleOverloadException 0 1

FuelDepletedException 0 1

DriverUnavailableException 0 1

InvalidStatusTransitionException 0 1

RouteEmptyException 0 1

RiderFatigueException 0 1

## Итого:

Поля: 168

Поведения: 154

Ассоциации: 54

Исключения: 15

Классы: 54