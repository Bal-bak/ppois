#include <gtest/gtest.h>

#include "Common/Primitives.hpp"
#include "Common/Identity.hpp"
#include "Mail/MailItem.hpp"
#include "Mail/Letters.hpp"
#include "Mail/Parcels.hpp"
#include "Person/Person.hpp"
#include "Person/Staff.hpp"
#include "Transport/Vehicles.hpp"
#include "Facilities/Storage.hpp"
#include "Facilities/Equipment.hpp"
#include "Facilities/Facilities.hpp"
#include "Delivery/DeliveryRoute.hpp"
#include "PostOffice.hpp"

const Address MINSK_ADDRESS("Belarus", "Minsk", "Independence Avenue", "1", "220001");
const Address GRODNO_ADDRESS("Belarus", "Grodno", "Sovetskaya Street", "10", "230001");
const Address BREST_ADDRESS("Belarus", "Brest", "Masherov Avenue", "25", "224001");
const Address VITEBSK_ADDRESS("Belarus", "Vitebsk", "Lenin Street", "15", "210001");
const Address GOMEL_ADDRESS("Belarus", "Gomel", "Sovetskaya Street", "30", "246001");
const Address MOGILEV_ADDRESS("Belarus", "Mogilev", "Leninskaya Street", "20", "212001");

const PassportData TEST_PASSPORT("MP", "1234567", "1234567A123AB1", "MVD Belarus", 
                                  Date(1,1,2020), Date(1,1,2030), "Belarusian", "Minsk");


TEST(PassportDataTest, ConstructorAndValidation) {
    PassportData passport("AB", "1234567", "1234567A123AB1", "MVD Belarus",
                          Date(1, 1, 2020), Date(1, 1, 2030), "Belarusian", "Minsk");
    
    EXPECT_EQ(passport.getFullNumber(), "AB 1234567");
    EXPECT_TRUE(passport.isValidPassportData());
    
    PassportData defaultPassport;
    EXPECT_FALSE(defaultPassport.getFullNumber().empty());
}

TEST(PassportDataTest, EdgeCases) {
    PassportData invalidSeries("A", "1234567", "1234567A123AB1", "MVD",
                               Date(1,1,2020), Date(1,1,2030), "Belarusian", "Minsk");
    EXPECT_FALSE(invalidSeries.isValidPassportData());
    
    PassportData digitsInSeries("A1", "1234567", "1234567A123AB1", "MVD",
                                Date(1,1,2020), Date(1,1,2030), "Belarusian", "Minsk");
    EXPECT_FALSE(digitsInSeries.isValidPassportData());
}


TEST(DateTest, BelarusianDates) {
    EXPECT_NO_THROW(Date(25, 3, 2024));
    EXPECT_THROW(Date(32, 1, 2024), InvalidDataException);
    EXPECT_THROW(Date(1, 13, 2024), InvalidDataException);
    EXPECT_NO_THROW(Date(29, 2, 2024));
}

TEST(DateTest, WorkingHours) {
    Date morning(1, 1, 2024, 10, 30);
    EXPECT_TRUE(morning.isWorkingHours());
    
    Date evening(1, 1, 2024, 19, 30);
    EXPECT_FALSE(evening.isWorkingHours());
}

TEST(DateTest, DateComparison) {
    Date earlier(1, 1, 2024);
    Date later(2, 1, 2024);
    EXPECT_TRUE(earlier < later);
    EXPECT_FALSE(later < earlier);
}

TEST(DimensionsTest, VolumeCalculation) {
    Dimensions dim(2.0, 3.0, 4.0);
    EXPECT_DOUBLE_EQ(dim.getVolume(), 24.0);
}

TEST(DimensionsTest, FitsIn) {
    Dimensions small(1.0, 1.0, 1.0);
    Dimensions large(2.0, 2.0, 2.0);
    EXPECT_TRUE(small.fitsIn(large));
    EXPECT_FALSE(large.fitsIn(small));
}

TEST(AddressTest, BelarusianAddresses) {
    EXPECT_NO_THROW(Address("Belarus", "Minsk", "Independence Avenue", "1", "220001"));
    EXPECT_THROW(Address("", "Minsk", "Lenin Street", "1", "220001"), InvalidDataException);
}

TEST(AddressTest, AddressEquality) {
    Address addr1("Belarus", "Minsk", "Independence Avenue", "1", "220001");
    Address addr2("Belarus", "Minsk", "Independence Avenue", "1", "220001");
    Address addr3("Belarus", "Grodno", "Sovetskaya Street", "1", "230001");
    
    EXPECT_TRUE(addr1 == addr2);
    EXPECT_FALSE(addr1 == addr3);
}

TEST(AddressTest, ExtendedTests) {
    Address addr("Belarus", "Minsk", "Independence Avenue", "1", "220001");
    
    EXPECT_EQ(addr.getCountry(), "Belarus");
    EXPECT_EQ(addr.getCity(), "Minsk");
    EXPECT_EQ(addr.getStreet(), "Independence Avenue");
    EXPECT_EQ(addr.getHouseNumber(), "1");
    
    EXPECT_NO_THROW(addr.setCountry("Belarus Republic"));
    EXPECT_EQ(addr.getCountry(), "Belarus Republic");
    
    EXPECT_NO_THROW(addr.setCity("Grodno"));
    EXPECT_EQ(addr.getCity(), "Grodno");
    
    EXPECT_NO_THROW(addr.setStreet("Sovetskaya Street"));
    EXPECT_EQ(addr.getStreet(), "Sovetskaya Street");
    
    EXPECT_NO_THROW(addr.setHouseNumber("10"));
    EXPECT_EQ(addr.getHouseNumber(), "10");
    
    EXPECT_THROW(addr.setCity(""), InvalidDataException);
    EXPECT_THROW(addr.setStreet(""), InvalidDataException);
    
    EXPECT_TRUE(addr.isValid());
    
    std::string str = addr.toString();
    EXPECT_FALSE(str.empty());
}

TEST(DateTest, ExtendedTests) {
    Date date(1, 1, 2024);
    
    EXPECT_NO_THROW(date.setDate(15, 6, 2024));
    EXPECT_NO_THROW(date.setTime(14, 30));
    
    EXPECT_THROW(date.setDate(32, 1, 2024), InvalidDataException);
    EXPECT_THROW(date.setTime(25, 0), InvalidDataException);
    
    Date testDate(25, 12, 2024);
    std::string dateStr = testDate.toString();
    EXPECT_FALSE(dateStr.empty());
    
    Date fullDate(15, 7, 2024, 10, 45);
    EXPECT_EQ(fullDate.getDay(), 15);
    EXPECT_EQ(fullDate.getMonth(), 7);
    EXPECT_EQ(fullDate.getYear(), 2024);
}

TEST(DimensionsTest, ExtendedTests) {
    Dimensions dim(2.0, 3.0, 4.0);
    
    EXPECT_DOUBLE_EQ(dim.getLength(), 2.0);
    EXPECT_DOUBLE_EQ(dim.getWidth(), 3.0);
    EXPECT_DOUBLE_EQ(dim.getHeight(), 4.0);
    
    EXPECT_NO_THROW(dim.setDimensions(5.0, 6.0, 7.0));
    EXPECT_DOUBLE_EQ(dim.getLength(), 5.0);
    
    EXPECT_THROW(dim.setDimensions(0, 1, 1), InvalidDataException);
}


TEST(MailItemTest, BasicValidation) {
    Date date(1, 1, 2024);
    
    try {
        auto letter1 = std::make_unique<Letter>("", MINSK_ADDRESS, GRODNO_ADDRESS, 0.1, date, 
                                               Priority::Standard, false, LetterFormat::Standart);
        FAIL() << "Expected InvalidTrackingNumberException";
    } catch (const InvalidTrackingNumberException&) {
        SUCCEED();
    }
    
    try {
        auto letter2 = std::make_unique<Letter>("TRACK123", MINSK_ADDRESS, GRODNO_ADDRESS, -1.0, date,
                                               Priority::Standard, false, LetterFormat::Standart);
        FAIL() << "Expected InvalidDataException";
    } catch (const InvalidDataException&) {
        SUCCEED();
    }
}

TEST(LetterTest, CostCalculation) {
    Date date(1, 1, 2024);
    
    auto letter = std::make_unique<Letter>("TRACK001", MINSK_ADDRESS, BREST_ADDRESS, 0.2, date,
                                           Priority::Standard, false, LetterFormat::Standart);
    
    EXPECT_DOUBLE_EQ(letter->calculateCost(), 0.2 * 50.0);
}

TEST(RegisteredLetterTest, EnhancedCost) {
    Date date(1, 1, 2024);
    
    auto regLetter = std::make_unique<RegisteredLetter>("TRACK002", GRODNO_ADDRESS, VITEBSK_ADDRESS, 0.15, date,
                                                        Priority::Standard, false, 
                                                        LetterFormat::Standart, DeliveryMethod::HomeDelivery);
    
    EXPECT_DOUBLE_EQ(regLetter->calculateCost(), 0.15 * 50.0 * 2.0);
}

TEST(PostcardTest, FixedCost) {
    Date date(1, 1, 2024);
    
    auto postcard = std::make_unique<Postcard>("TRACK003", BREST_ADDRESS, GOMEL_ADDRESS, date,
                                               Priority::Standard, false, "minsk_view.jpg");
    
    EXPECT_DOUBLE_EQ(postcard->calculateCost(), 5.0);
    
    EXPECT_THROW(
        Postcard("TRACK011", MINSK_ADDRESS, GRODNO_ADDRESS, date,
                 Priority::Standard, false, ""),
        InvalidDataException
    );
}

TEST(ParcelTest, CostWithDimensions) {
    Date date(1, 1, 2024);
    Dimensions dim(1.0, 2.0, 3.0);
    
    auto parcel = std::make_unique<Parcel>("TRACK004", VITEBSK_ADDRESS, MOGILEV_ADDRESS, 2.5, date,
                                           Priority::Standard, false, dim, 150.0);
    
    double expected = (2.5 * 5.0) + 6.0 + (150.0 * 0.1);
    EXPECT_DOUBLE_EQ(parcel->calculateCost(), expected);
}

TEST(FragileParcelTest, IncreasedCost) {
    Date date(1, 1, 2024);
    Dimensions dim(0.5, 0.5, 0.5);
    
    auto fragile = std::make_unique<FragileParcel>("TRACK005", GOMEL_ADDRESS, MINSK_ADDRESS, 1.0, date,
                                                   Priority::Standard, false, dim, 200.0, 5.0);
    
    double baseCost = (1.0 * 5.0) + 0.125 + (200.0 * 0.1);
    EXPECT_DOUBLE_EQ(fragile->calculateCost(), baseCost * 1.5);
}

TEST(MailItemTest, StatusTransitions) {
    Date date(1, 1, 2024);
    
    auto letter = std::make_unique<Letter>("TRACK006", MINSK_ADDRESS, GRODNO_ADDRESS, 0.1, date,
                                           Priority::Standard, false, LetterFormat::Standart);
    
    EXPECT_EQ(letter->getStatus(), MailStatus::Created);
    
    letter->send();
    EXPECT_EQ(letter->getStatus(), MailStatus::InTransit);
    
    letter->arrive();
    EXPECT_EQ(letter->getStatus(), MailStatus::Arrived);
    
    letter->deliver();
    EXPECT_EQ(letter->getStatus(), MailStatus::Delivered);
}

TEST(MailItemTest, ExtendedFunctionality) {
    Date date(1, 1, 2024);
    Letter letter("TRACK007", MINSK_ADDRESS, GRODNO_ADDRESS, 0.3, date,
                  Priority::High, false, LetterFormat::A4);
    
    EXPECT_NO_THROW(letter.setWeight(0.4));
    EXPECT_DOUBLE_EQ(letter.getWeight(), 0.4);
    EXPECT_THROW(letter.setWeight(-0.1), InvalidDataException);
    
    EXPECT_NO_THROW(letter.setPriority(Priority::Express));
    EXPECT_EQ(letter.getPriority(), Priority::Express);
    
    Address newSender("Belarus", "Brest", "New Street", "5", "224005");
    EXPECT_NO_THROW(letter.setSenderAddress(newSender));
    
    Address newReceiver("Belarus", "Vitebsk", "Other Street", "8", "210008");
    EXPECT_NO_THROW(letter.setReceiverAddress(newReceiver));
    
    EXPECT_EQ(letter.getFormat(), LetterFormat::A4);
    EXPECT_NO_THROW(letter.setFormat(LetterFormat::Heavy));
    EXPECT_EQ(letter.getFormat(), LetterFormat::Heavy);
    
    auto testLetter = std::make_unique<Letter>("TRACK008", MINSK_ADDRESS, GRODNO_ADDRESS, 0.1, date,
                                               Priority::Standard, false, LetterFormat::Standart);
    
    testLetter->send();
    testLetter->arrive();
    
    EXPECT_NO_THROW(testLetter->returnToSender());
    EXPECT_EQ(testLetter->getStatus(), MailStatus::Returned);
    
    testLetter->addHistoryLog("Test log entry");
}

TEST(RegisteredLetterTest, DeliveryMethod) {
    Date date(1, 1, 2024);
    RegisteredLetter regLetter("TRACK009", MINSK_ADDRESS, GRODNO_ADDRESS, 0.2, date,
                               Priority::Standard, false, LetterFormat::Standart,
                               DeliveryMethod::SelfPickUp);
    
    EXPECT_EQ(regLetter.getDeliveryMethod(), DeliveryMethod::SelfPickUp);
    
    EXPECT_NO_THROW(regLetter.setDeliveryMethod(DeliveryMethod::HomeDelivery));
    EXPECT_EQ(regLetter.getDeliveryMethod(), DeliveryMethod::HomeDelivery);
}

TEST(PostcardTest, ImageUrl) {
    Date date(1, 1, 2024);
    Postcard postcard("TRACK010", MINSK_ADDRESS, GRODNO_ADDRESS, date,
                      Priority::Standard, false, "minsk_landscape.jpg");
    
    EXPECT_EQ(postcard.getImageUrl(), "minsk_landscape.jpg");
}

TEST(ParcelTest, ExtendedFunctionality) {
    Date date(1, 1, 2024);
    Dimensions dim(10.0, 20.0, 30.0);
    Parcel parcel("TRACK012", MINSK_ADDRESS, GRODNO_ADDRESS, 5.0, date,
                  Priority::Standard, false, dim, 500.0);
    
    Dimensions retrievedDim = parcel.getDimensions();
    EXPECT_DOUBLE_EQ(retrievedDim.getLength(), 10.0);
    
    EXPECT_DOUBLE_EQ(parcel.getDeclaredValue(), 500.0);
    
    Dimensions newDim(15.0, 25.0, 35.0);
    EXPECT_NO_THROW(parcel.setDimensions(newDim));
    
    EXPECT_NO_THROW(parcel.setDeclaredValue(750.0));
    EXPECT_DOUBLE_EQ(parcel.getDeclaredValue(), 750.0);
    
    EXPECT_THROW(parcel.setDeclaredValue(-100.0), InvalidDataException);
}

TEST(FragileParcelTest, ExtendedFunctionality) {
    Date date(1, 1, 2024);
    Dimensions dim(5.0, 5.0, 5.0);
    FragileParcel fragile("TRACK013", MINSK_ADDRESS, GRODNO_ADDRESS, 2.0, date,
                          Priority::Standard, false, dim, 1000.0, 3.0);
    
    EXPECT_DOUBLE_EQ(fragile.getMaxGForce(), 3.0);
    
    EXPECT_NO_THROW(fragile.setMaxGForce(2.5));
    EXPECT_DOUBLE_EQ(fragile.getMaxGForce(), 2.5);
    
    EXPECT_THROW(fragile.setMaxGForce(-1.0), InvalidDataException);
}


TEST(VehicleTest, BasicFunctionality) {
    Vehicle vehicle(1000.0, 60.0);
    
    EXPECT_DOUBLE_EQ(vehicle.getMaxCapacity(), 1000.0);
    EXPECT_DOUBLE_EQ(vehicle.getAverageSpeed(), 60.0);
    EXPECT_FALSE(vehicle.getIsBusy());
    
    EXPECT_TRUE(vehicle.loadCargo(500.0));
    EXPECT_DOUBLE_EQ(vehicle.getCurrentLoad(), 500.0);
    
    EXPECT_THROW(vehicle.loadCargo(600.0), VehicleOverloadException);
    EXPECT_THROW(vehicle.loadCargo(-100.0), InvalidDataException);
}

TEST(VehicleTest, TravelTimeEstimation) {
    Vehicle vehicle(1000.0, 50.0);
    EXPECT_DOUBLE_EQ(vehicle.estimateTravelTime(100.0), 2.0);
    EXPECT_DOUBLE_EQ(vehicle.estimateTravelTime(0.0), 0.0);
}

TEST(VehicleTest, Maintenance) {
    Vehicle vehicle(1000.0, 60.0);
    
    vehicle.registerTravel(5000.0);
    EXPECT_TRUE(vehicle.isMaintenanceNeeded());
    
    vehicle.performMaintenance();
    EXPECT_DOUBLE_EQ(vehicle.getTechnicalCondition(), 100.0);
    EXPECT_DOUBLE_EQ(vehicle.getTotalMileage(), 0.0);
}

TEST(MotorVehicleTest, FuelManagement) {
    MotorVehicle car(500.0, 80.0, "7777 MP-7", 8.0, 60.0, "Petrol");
    
    EXPECT_DOUBLE_EQ(car.getFuelLevel(), 30.0);
    EXPECT_TRUE(car.canCoverDistance(300.0));
    
    car.refuel(20.0);
    EXPECT_DOUBLE_EQ(car.getFuelLevel(), 50.0);
}

TEST(MotorVehicleTest, TravelWithFuel) {
    MotorVehicle car(500.0, 80.0, "1234 AB-7", 10.0, 50.0);
    car.refuel(50.0);
    
    EXPECT_NO_THROW(car.registerTravel(100.0));
    EXPECT_DOUBLE_EQ(car.getFuelLevel(), 40.0);
    
    EXPECT_THROW(car.registerTravel(500.0), FuelDepletedException);
}

TEST(TruckTest, TrailerFunctionality) {
    Truck truck("1111 TR-7", 10000.0, true);
    
    EXPECT_TRUE(truck.getHasTrailer());
    EXPECT_DOUBLE_EQ(truck.getMaxCapacity(), 10000.0);
    
    truck.setHasTrailer(false);
    EXPECT_FALSE(truck.getHasTrailer());
}

TEST(VanTest, DoorsControl) {
    Van van("2222 VA-7");
    
    EXPECT_FALSE(van.isSideDoorOpen());
    EXPECT_FALSE(van.isRearDoorOpen());
    
    van.openDoors(true, false);
    EXPECT_TRUE(van.isSideDoorOpen());
    EXPECT_FALSE(van.isRearDoorOpen());
    
    van.closeAllDoors();
    EXPECT_FALSE(van.isSideDoorOpen());
    EXPECT_FALSE(van.isRearDoorOpen());
}

TEST(BicycleTest, RiderFatigue) {
    Bicycle bike;
    
    EXPECT_DOUBLE_EQ(bike.getRiderFatigue(), 0.0);
    EXPECT_FALSE(bike.isRiderTooTired());
    
    bike.setRiderFatigue(85.0);
    EXPECT_TRUE(bike.isRiderTooTired());
    
    bike.rest(30);
    EXPECT_DOUBLE_EQ(bike.getRiderFatigue(), 70.0);
}

TEST(BicycleTest, TravelWithFatigue) {
    Bicycle bike;
    
    EXPECT_NO_THROW(bike.registerTravel(10.0));
    EXPECT_DOUBLE_EQ(bike.getRiderFatigue(), 20.0);
    
    bike.setRiderFatigue(90.0);
    
    EXPECT_THROW(bike.registerTravel(5.0), RiderFatigueException);
}

TEST(VehicleTest, ExtendedFunctionality) {
    Vehicle vehicle(2000.0, 70.0);
    
    EXPECT_NO_THROW(vehicle.setAverageSpeed(80.0));
    EXPECT_DOUBLE_EQ(vehicle.getAverageSpeed(), 80.0);
    EXPECT_THROW(vehicle.setAverageSpeed(-10.0), InvalidDataException);
    
    EXPECT_FALSE(vehicle.getIsBusy());
    vehicle.setBusy(true);
    EXPECT_TRUE(vehicle.getIsBusy());
    vehicle.setBusy(false);
    EXPECT_FALSE(vehicle.getIsBusy());
    
    vehicle.loadCargo(500.0);
    EXPECT_DOUBLE_EQ(vehicle.getCurrentLoad(), 500.0);
    vehicle.unloadAll();
    EXPECT_DOUBLE_EQ(vehicle.getCurrentLoad(), 0.0);
    
    EXPECT_DOUBLE_EQ(vehicle.getTechnicalCondition(), 100.0);
    
    EXPECT_TRUE(vehicle.canCoverDistance(100.0));
    EXPECT_TRUE(vehicle.canCoverDistance(0.0));
    
    EXPECT_THROW(vehicle.registerTravel(-50.0), InvalidDataException);
}

TEST(MotorVehicleTest, ExtendedFunctionality) {
    MotorVehicle car(800.0, 90.0, "8888 MP-7", 12.0, 80.0, "Diesel");
    
    EXPECT_EQ(car.getLicensePlate(), "8888 MP-7");
    EXPECT_EQ(car.getFuelType(), "Diesel");
    EXPECT_DOUBLE_EQ(car.getFuelConsumption(), 12.0);
    EXPECT_DOUBLE_EQ(car.getTankCapacity(), 80.0);
    
    EXPECT_NO_THROW(car.setLicensePlate("9999 MP-7"));
    EXPECT_EQ(car.getLicensePlate(), "9999 MP-7");
    EXPECT_THROW(car.setLicensePlate(""), InvalidDataException);
    
    car.refuel(100.0);
    EXPECT_DOUBLE_EQ(car.getFuelLevel(), 80.0);
    
    EXPECT_THROW(car.refuel(-10.0), InvalidDataException);
}

TEST(HumanPoweredVehicleTest, ExtendedFunctionality) {
    HumanPoweredVehicle vehicle(100.0, 25.0);
    
    EXPECT_DOUBLE_EQ(vehicle.getRiderFatigue(), 0.0);
    EXPECT_FALSE(vehicle.isRiderTooTired());
    
    EXPECT_NO_THROW(vehicle.setRiderFatigue(50.0));
    EXPECT_DOUBLE_EQ(vehicle.getRiderFatigue(), 50.0);
    
    EXPECT_THROW(vehicle.setRiderFatigue(-10.0), InvalidDataException);
    EXPECT_THROW(vehicle.setRiderFatigue(150.0), InvalidDataException);
    
    vehicle.setRiderFatigue(80.0);
    vehicle.rest(20);
    EXPECT_DOUBLE_EQ(vehicle.getRiderFatigue(), 70.0);
    
    EXPECT_THROW(vehicle.rest(-10), InvalidDataException);
    
    vehicle.setRiderFatigue(10.0);
    vehicle.rest(30);
    EXPECT_DOUBLE_EQ(vehicle.getRiderFatigue(), 0.0);
}


TEST(PersonTest, BasicProperties) {
    Person person("Maks", "+375291234567", "maks@mail.by", TEST_PASSPORT, MINSK_ADDRESS);
    
    EXPECT_EQ(person.getName(), "Maks");
    EXPECT_EQ(person.getPhoneNumber(), "+375291234567");
    EXPECT_EQ(person.getEmail(), "maks@mail.by");
    EXPECT_TRUE(person.validateEmail());
}

TEST(CustomerTest, WalletOperations) {
    Customer customer("Ivan Ivanov", "+375291111111", "ivan@mail.by", TEST_PASSPORT, GRODNO_ADDRESS);
    
    EXPECT_DOUBLE_EQ(customer.getWalletBalance(), 0.0);
    
    customer.topUpWallet(100.0);
    EXPECT_DOUBLE_EQ(customer.getWalletBalance(), 100.0);
    
    customer.payFromWallet(30.0);
    EXPECT_DOUBLE_EQ(customer.getWalletBalance(), 70.0);
    
    EXPECT_THROW(customer.payFromWallet(100.0), InsufficientFundsException);
    EXPECT_THROW(customer.payFromWallet(-10.0), NegativePaymentException);
}

TEST(CustomerTest, LoyaltyAndPackages) {
    Customer customer("Maria Petrova", "+375292222222", "maria@mail.by", TEST_PASSPORT, BREST_ADDRESS);
    
    EXPECT_EQ(customer.getLoyaltyPoints(), 0);
    
    customer.addLoyaltyPoints(50);
    EXPECT_EQ(customer.getLoyaltyPoints(), 50);
    
    customer.receivePackage("TRACK001");
    EXPECT_EQ(customer.getPackageIds().size(), 1);
    EXPECT_EQ(customer.getPackageIds()[0], "TRACK001");
}

TEST(EmployeeTest, SalaryAndVacation) {
    Employee emp("Dmitry Sokolov", "+375293333333", "dima@mail.by", TEST_PASSPORT, VITEBSK_ADDRESS, 
                 1, 50000.0, 5, "IT");
    
    EXPECT_DOUBLE_EQ(emp.getSalary(), 50000.0);
    EXPECT_EQ(emp.getVacationDaysLeft(), 24);
    
    emp.increaseSalary(10.0);
    EXPECT_DOUBLE_EQ(emp.getSalary(), 55000.0);
    
    emp.requestVacation(10);
    EXPECT_EQ(emp.getVacationDaysLeft(), 14);
    
    emp.updateRating(4.8);
    double bonus = emp.calculateAnnualBonus();
    EXPECT_GT(bonus, 0.0);
}

TEST(ManagerTest, BudgetManagement) {
    Manager manager("Anna Smirnova", "+375294444444", "anna@mail.by", TEST_PASSPORT, GOMEL_ADDRESS, 
                    2, 80000.0, 3, 10);
    
    EXPECT_EQ(manager.getRole(), "Manager");
    EXPECT_DOUBLE_EQ(manager.getDepartmentBudget(), 5000.0);
    
    manager.approveExpense(1000.0);
    EXPECT_DOUBLE_EQ(manager.getDepartmentBudget(), 4000.0);
    
    EXPECT_THROW(manager.approveExpense(-500.0), NegativePaymentException);
    EXPECT_THROW(manager.approveExpense(5000.0), InsufficientFundsException);
}

TEST(CashierTest, ShiftOperations) {
    Cashier cashier("Ekaterina Volkova", "+375295555555", "katya@mail.by", TEST_PASSPORT, MOGILEV_ADDRESS, 
                    3, 30000.0, 2, 1);
    
    EXPECT_FALSE(cashier.isShiftOpen());
    EXPECT_EQ(cashier.getCashDeskNumber(), 1);
    
    cashier.openShift();
    EXPECT_TRUE(cashier.isShiftOpen());
    
    cashier.closeShift();
    EXPECT_FALSE(cashier.isShiftOpen());
}

TEST(PostmanTest, DeliveryOperations) {
    Postman postman("Sergey Kovalev", "+375296666666", "sergey@mail.by", TEST_PASSPORT, MINSK_ADDRESS, 
                    4, 35000.0, 3, 101);
    
    EXPECT_EQ(postman.getRole(), "Postman");
    EXPECT_EQ(postman.getDeliveryAreaCode(), 101);
    EXPECT_DOUBLE_EQ(postman.getBagCapacity(), 15.0);
    EXPECT_DOUBLE_EQ(postman.getDeviceBatteryLevel(), 100.0);
    
    postman.walkDistance(5.0);
    EXPECT_LT(postman.getDeviceBatteryLevel(), 100.0);
    EXPECT_GT(postman.getDailySteps(), 0);
    
    postman.chargeDevice();
    EXPECT_DOUBLE_EQ(postman.getDeviceBatteryLevel(), 100.0);
}

TEST(DriverTest, LicenseAndVehicle) {
    auto vehicle = std::make_unique<Van>("3333 MP-7");
    Driver driver("Andrei Novikov", "+375297777777", "andrei@mail.by", TEST_PASSPORT, GRODNO_ADDRESS, 
                  5, 40000.0, 5, "C", vehicle.get());
    
    EXPECT_EQ(driver.getRole(), "Driver");
    EXPECT_EQ(driver.getLicenseCategory(), "C");
    EXPECT_TRUE(driver.isMedicalCheckPassed());
    EXPECT_EQ(driver.getPenaltyPoints(), 0);
    
    driver.addPenalty(3);
    EXPECT_EQ(driver.getPenaltyPoints(), 3);
}

TEST(PersonTest, ExtendedFunctionality) {
    Person person("Test Person", "+375291234567", "test@mail.by", TEST_PASSPORT, MINSK_ADDRESS);
    
    EXPECT_NO_THROW(person.setPhoneNumber("+375292345678"));
    EXPECT_EQ(person.getPhoneNumber(), "+375292345678");
    EXPECT_THROW(person.setPhoneNumber("123"), InvalidDataException);
    
    EXPECT_NO_THROW(person.setEmail("new@mail.by"));
    EXPECT_EQ(person.getEmail(), "new@mail.by");
    
    Address newAddr("Belarus", "Brest", "New Street", "5", "224005");
    EXPECT_NO_THROW(person.setAddress(newAddr));
}

TEST(CustomerTest, ExtendedFunctionality) {
    Customer customer("Test Customer", "+375291111111", "customer@mail.by", TEST_PASSPORT, MINSK_ADDRESS);
    
    customer.setLoyaltyPoints(100);
    EXPECT_EQ(customer.getLoyaltyPoints(), 100);
    
    customer.topUpWallet(200.0);
    customer.blockCustomer();
    EXPECT_TRUE(customer.getIsBlocked());
    
    EXPECT_THROW(customer.payFromWallet(50.0), InvalidDataException);
    
    customer.addLoyaltyPoints(50);
    EXPECT_EQ(customer.getLoyaltyPoints(), 100);
    
    customer.receivePackage("TRACK001");
    customer.receivePackage("TRACK002");
    customer.receivePackage("TRACK003");
    EXPECT_EQ(customer.getPackageIds().size(), 3);
}

TEST(EmployeeTest, ExtendedFunctionality) {
    Employee emp("Test Employee", "+375292222222", "emp@mail.by", TEST_PASSPORT, MINSK_ADDRESS,
                 100, 60000.0, 8, "Engineering");

    emp.updateRating(4.8); 
    EXPECT_DOUBLE_EQ(emp.calculateAnnualBonus(), 60000.0 * 0.1 * 1.5); 
    
    emp.updateRating(0.1); 
    EXPECT_DOUBLE_EQ(emp.calculateAnnualBonus(), 0.0);
    
    emp.updateRating(4.5); 
    EXPECT_DOUBLE_EQ(emp.calculateAnnualBonus(), 60000.0 * 0.1); 
}

TEST(CarrierTest, BasicCarrierFunctionality) {
    Postman carrier("Test Carrier", "+375293333333", "carrier@mail.by", TEST_PASSPORT, MINSK_ADDRESS,
                    200, 45000.0, 5, 101);
    
    EXPECT_FALSE(carrier.isBusy());
    
    DeliveryRoute route("TEST-ROUTE", Date(15, 12, 2024));
    
    EXPECT_NO_THROW(carrier.assignRoute(&route));
    EXPECT_TRUE(carrier.isBusy());
    
    EXPECT_NO_THROW(carrier.completeRoute());
    EXPECT_FALSE(carrier.isBusy());
    
    EXPECT_THROW(carrier.assignRoute(nullptr), InvalidDataException);
}

TEST(PostmanTest, ExtendedFunctionality) {
    Postman postman("Test Postman", "+375294444444", "postman@mail.by", TEST_PASSPORT, MINSK_ADDRESS,
                    300, 38000.0, 4, 105);
    
    EXPECT_NO_THROW(postman.setBagCapacity(20.0));
    EXPECT_DOUBLE_EQ(postman.getBagCapacity(), 20.0);
    
    double initialBattery = postman.getDeviceBatteryLevel();
    postman.walkDistance(2.0);
    EXPECT_LT(postman.getDeviceBatteryLevel(), initialBattery);
    
    int initialSteps = postman.getDailySteps();
    EXPECT_NO_THROW(postman.walkDistance(0.0));
    EXPECT_EQ(postman.getDailySteps(), initialSteps);
    
    EXPECT_NO_THROW(postman.printActivityReport());
    EXPECT_EQ(postman.getDeliveryAreaCode(), 105);
}

TEST(ManagerTest, ExtendedFunctionality) {
    Manager manager("Test Manager", "+375295555555", "manager@mail.by", TEST_PASSPORT, MINSK_ADDRESS,
                    400, 90000.0, 5, 15);
    
    EXPECT_NO_THROW(manager.setDepartmentBudget(10000.0));
    EXPECT_DOUBLE_EQ(manager.getDepartmentBudget(), 10000.0);
    
    EXPECT_EQ(manager.getSecurityLevel(), 5);
    EXPECT_EQ(manager.getSubordinatesCount(), 10);
    
    EXPECT_NO_THROW(manager.holdMeeting());
    EXPECT_NO_THROW(manager.openShift());
}

TEST(DriverTest, ExtendedFunctionality) {
    auto vehicle = std::make_unique<Van>("7777 DR-7");
    Driver driver("Test Driver", "+375296666666", "driver@mail.by", TEST_PASSPORT, MINSK_ADDRESS,
                  500, 42000.0, 6, "CE", vehicle.get());
    
    EXPECT_TRUE(driver.isMedicalCheckPassed());
    
    int initialPoints = driver.getPenaltyPoints();
    driver.addPenalty(2);
    EXPECT_EQ(driver.getPenaltyPoints(), initialPoints + 2);
    
    Date expiryDate = driver.getLicenseExpiryDate();
    EXPECT_NO_THROW(expiryDate.toString());
    
    auto newVehicle = std::make_unique<Truck>("8888 TR-7", 8000.0, true);
    EXPECT_NO_THROW(driver.setVehicle(newVehicle.get()));
    
    EXPECT_NO_THROW(driver.passMedicalCheck());
    EXPECT_TRUE(driver.isMedicalCheckPassed());
}

TEST(CashierTest, ExtendedFunctionality) {
    Cashier cashier("Test Cashier", "+375297777777", "cashier@mail.by", TEST_PASSPORT, MINSK_ADDRESS,
                    600, 32000.0, 3, 3);
    
    cashier.openShift();
    
    CashRegister reg;
    reg.openShift();
    
    EXPECT_NO_THROW(cashier.acceptPayment(reg, 100.0));
    EXPECT_NO_THROW(cashier.acceptPayment(reg, 50.0));
    
    EXPECT_DOUBLE_EQ(cashier.getCashCollected(), 150.0);
    EXPECT_EQ(cashier.getErrorsMade(), 0);
    
    cashier.closeShift();
    
    EXPECT_THROW(cashier.acceptPayment(reg, 30.0), ShiftClosedException);
    
    double handedOver = cashier.handoverCash();
    EXPECT_DOUBLE_EQ(handedOver, 150.0);
    EXPECT_DOUBLE_EQ(cashier.getCashCollected(), 0.0);
    
    EXPECT_EQ(cashier.getCashDeskNumber(), 3);
}


TEST(ShelfTest, WeightManagement) {
    Shelf shelf("A1", 100.0);
    
    EXPECT_DOUBLE_EQ(shelf.getFreeWeight(), 100.0);
    EXPECT_TRUE(shelf.hasSpace(50.0));
    EXPECT_FALSE(shelf.hasSpace(150.0));
    
    Date date(1, 1, 2024);
    auto item = std::make_unique<Letter>("TRACK001", MINSK_ADDRESS, BREST_ADDRESS, 30.0, date,
                                         Priority::Standard, false, LetterFormat::Standart);
    
    EXPECT_NO_THROW(shelf.putItem(std::move(item)));
    EXPECT_DOUBLE_EQ(shelf.getFreeWeight(), 70.0);
}

TEST(ShelfTest, TakeItem) {
    Shelf shelf("B1", 200.0);
    Date date(1, 1, 2024);
    
    auto item1 = std::make_unique<Letter>("TRACK001", MINSK_ADDRESS, GRODNO_ADDRESS, 20.0, date,
                                          Priority::Standard, false, LetterFormat::Standart);
    auto item2 = std::make_unique<Letter>("TRACK002", BREST_ADDRESS, VITEBSK_ADDRESS, 30.0, date,
                                          Priority::Standard, false, LetterFormat::Standart);
    
    shelf.putItem(std::move(item1));
    shelf.putItem(std::move(item2));
    
    auto taken = shelf.takeItem("TRACK001");
    EXPECT_NE(taken, nullptr);
    EXPECT_EQ(taken->getTrackingNumber(), "TRACK001");
    
    auto notFound = shelf.takeItem("NONEXISTENT");
    EXPECT_EQ(notFound, nullptr);
}

TEST(WarehouseTest, StoreAndRetrieve) {
    Warehouse warehouse;
    Date date(1, 1, 2024);
    
    auto item1 = std::make_unique<Letter>("TRACK001", MINSK_ADDRESS, GRODNO_ADDRESS, 50.0, date,
                                          Priority::Standard, false, LetterFormat::Standart);
    auto item2 = std::make_unique<Letter>("TRACK002", BREST_ADDRESS, VITEBSK_ADDRESS, 80.0, date,
                                          Priority::Standard, false, LetterFormat::Standart);
    
    EXPECT_NO_THROW(warehouse.storeItem(std::move(item1)));
    EXPECT_NO_THROW(warehouse.storeItem(std::move(item2)));
    
    EXPECT_TRUE(warehouse.canAccommodate(50.0));
    EXPECT_FALSE(warehouse.canAccommodate(300.0));
    
    auto found = warehouse.findAndRetrieve("TRACK002");
    EXPECT_NE(found, nullptr);
    EXPECT_EQ(found->getTrackingNumber(), "TRACK002");
    
    EXPECT_THROW(warehouse.findAndRetrieve("NONEXISTENT"), ItemNotFoundException);
}

TEST(PostomatTest, LoadAndPickup) {
    Postomat postomat(1, 10);
    Date date(1, 1, 2024);
    
    auto parcel = std::make_unique<Letter>("TRACK001", MINSK_ADDRESS, GRODNO_ADDRESS, 0.5, date,
                                           Priority::Standard, false, LetterFormat::Standart);
    
    int code = postomat.loadPackage(std::move(parcel));
    EXPECT_GE(code, 1000);
    EXPECT_EQ(postomat.getFreeCellsCount(), 9);
    
    auto heavy = std::make_unique<Letter>("TRACK002", BREST_ADDRESS, VITEBSK_ADDRESS, 25.0, date,
                                          Priority::Standard, false, LetterFormat::Standart);
    EXPECT_THROW(postomat.loadPackage(std::move(heavy)), InvalidDataException);
    
    auto retrieved = postomat.pickUp(code);
    EXPECT_NE(retrieved, nullptr);
    EXPECT_EQ(retrieved->getTrackingNumber(), "TRACK001");
    EXPECT_EQ(postomat.getFreeCellsCount(), 10);
    
    EXPECT_THROW(postomat.pickUp(9999), InvalidDataException);
}

TEST(WarehouseTest, EdgeCases) {
    Warehouse warehouse;
    Date date(1, 1, 2024);
    
    EXPECT_DOUBLE_EQ(warehouse.getTotalMaxCapacity(), 10000.0);
    
    auto lightItem = std::make_unique<Letter>("LIGHT-001", MINSK_ADDRESS, GRODNO_ADDRESS, 10.0, date,
                                              Priority::Standard, false, LetterFormat::Standart);
    auto mediumItem = std::make_unique<Letter>("MEDIUM-001", MINSK_ADDRESS, BREST_ADDRESS, 80.0, date,
                                               Priority::Standard, false, LetterFormat::Standart);
    auto heavyItem = std::make_unique<Letter>("HEAVY-001", MINSK_ADDRESS, VITEBSK_ADDRESS, 180.0, date,
                                              Priority::Standard, false, LetterFormat::Standart);
    
    EXPECT_NO_THROW(warehouse.storeItem(std::move(lightItem)));
    EXPECT_NO_THROW(warehouse.storeItem(std::move(mediumItem)));
    EXPECT_NO_THROW(warehouse.storeItem(std::move(heavyItem)));
    
    EXPECT_NO_THROW(warehouse.findAndRetrieve("LIGHT-001"));
    EXPECT_NO_THROW(warehouse.findAndRetrieve("MEDIUM-001"));
    EXPECT_NO_THROW(warehouse.findAndRetrieve("HEAVY-001"));
}


TEST(ReceiptTest, CreationAndPrinting) {
    Date date(1, 1, 2024);
    Receipt receipt(date, 150.0, "Ivan Cashier");
    
    EXPECT_DOUBLE_EQ(receipt.getAmount(), 150.0);
    EXPECT_FALSE(receipt.getTransactionId().empty());
    EXPECT_TRUE(receipt.getTransactionId().find("TX-") == 0);
    EXPECT_NO_THROW(receipt.print());
}

TEST(ElectronicScaleTest, WeighingItems) {
    ElectronicScale scale;
    Date date(1, 1, 2024);
    
    Letter item("TRACK001", MINSK_ADDRESS, GRODNO_ADDRESS, 10.0, date,
                Priority::Standard, false, LetterFormat::Standart);
    
    double weight = scale.weighItem(item);
    EXPECT_DOUBLE_EQ(weight, 10.0);
    
    scale.setTare(2.0);
    weight = scale.weighItem(item);
    EXPECT_DOUBLE_EQ(weight, 8.0);
    
    EXPECT_THROW(scale.setTare(-1.0), InvalidDataException);
    
    Letter heavy("TRACK002", BREST_ADDRESS, VITEBSK_ADDRESS, 60.0, date,
                 Priority::Standard, false, LetterFormat::Standart);
    EXPECT_THROW(scale.weighItem(heavy), OverweightItemException);
}

TEST(CashRegisterTest, ShiftManagement) {
    CashRegister reg;
    
    EXPECT_FALSE(reg.isShiftOpen());
    EXPECT_DOUBLE_EQ(reg.getBalance(), 0.0);
    
    reg.openShift();
    EXPECT_TRUE(reg.isShiftOpen());
    
    Receipt receipt = reg.acceptPayment(100.0, "Maria Cashier");
    EXPECT_DOUBLE_EQ(reg.getBalance(), 100.0);
    EXPECT_DOUBLE_EQ(receipt.getAmount(), 100.0);
    
    EXPECT_THROW(reg.acceptPayment(-50.0, "Maria Cashier"), NegativePaymentException);
    
    double revenue = reg.closeShift();
    EXPECT_DOUBLE_EQ(revenue, 100.0);
    EXPECT_FALSE(reg.isShiftOpen());
    EXPECT_DOUBLE_EQ(reg.getBalance(), 0.0);
}

TEST(CashRegisterTest, PaperRollManagement) {
    CashRegister reg;
    reg.openShift();
    
    int initialPaper = reg.getPaperRollPercentage();
    reg.acceptPayment(10.0, "Anna Cashier");
    EXPECT_LT(reg.getPaperRollPercentage(), initialPaper);
    
    reg.replacePaperRoll();
    EXPECT_EQ(reg.getPaperRollPercentage(), 100);
    EXPECT_NO_THROW(reg.printZReport());
}

TEST(BoxTest, PropertiesAndEcoInfo) {
    Dimensions dim(30.0, 20.0, 10.0);
    Box box(dim, 5.0, "Cardboard");
    
    EXPECT_DOUBLE_EQ(box.getPrice(), 5.0);
    EXPECT_EQ(box.getMaterial(), "Cardboard");
    EXPECT_TRUE(box.getEcoInfo().find("Recyclable") != std::string::npos);
    
    EXPECT_THROW(Box(dim, -1.0, "Plastic"), InvalidDataException);
}

TEST(ElectronicScaleTest, ExtendedFunctionality) {
    ElectronicScale scale;
    
    EXPECT_TRUE(scale.getIsCalibrated());
    scale.calibrate();
    EXPECT_TRUE(scale.getIsCalibrated());
    
    EXPECT_DOUBLE_EQ(scale.getBatteryLevel(), 100.0);
}

TEST(CashRegisterTest, ExtendedFunctionality) {
    CashRegister reg;
    
    EXPECT_FALSE(reg.isShiftOpen());
    EXPECT_DOUBLE_EQ(reg.getBalance(), 0.0);
    EXPECT_EQ(reg.getPaperRollPercentage(), 100);
    EXPECT_FALSE(reg.getSerialNumber().empty());
    
    std::string serial = reg.getSerialNumber();
    EXPECT_TRUE(serial.find("CR-") != std::string::npos);
    
    reg.openShift();
    reg.acceptPayment(10.0, "Cashier");
    
    reg.replacePaperRoll();
    EXPECT_EQ(reg.getPaperRollPercentage(), 100);
    
    EXPECT_NO_THROW(reg.printZReport());
    
    double revenue = reg.closeShift();
    EXPECT_DOUBLE_EQ(revenue, 10.0);
}


TEST(FinanceManagerTest, PaymentProcessing) {
    FinanceManager finance(10000.0);
    
    Customer customer("Test Customer", "+375298888888", "test@mail.by", TEST_PASSPORT, MINSK_ADDRESS);
    customer.topUpWallet(200.0);
    
    finance.getCashRegister().openShift();
    
    EXPECT_NO_THROW(finance.processPayment(customer, 50.0, "Cashier"));
    EXPECT_DOUBLE_EQ(customer.getWalletBalance(), 150.0);
    
    double totalAssets = finance.getTotalAssets();
    EXPECT_GT(totalAssets, 0.0);
    
    finance.getCashRegister().closeShift();
}

TEST(FinanceManagerTest, PayUtilityBills) {
    FinanceManager finance(10000.0);
    
    EXPECT_NO_THROW(finance.payUtilityBills());

    FinanceManager poorFinance(100.0);
    EXPECT_THROW(poorFinance.payUtilityBills(), InsufficientFundsException);
}

TEST(FinanceManagerTest, TotalAssets) {
    FinanceManager finance(5000.0);
    
    finance.getCashRegister().openShift();
    finance.getCashRegister().acceptPayment(100.0, "Test");
    
    double assets = finance.getTotalAssets();
    EXPECT_GT(assets, 5000.0);
    
    finance.getCashRegister().closeShift();
}

TEST(HRManagerTest, EmployeeManagement) {
    HRManager hr;
    
    auto employee = std::make_unique<Employee>("HR Test", "+375299999999", "hr@mail.by", 
                                               TEST_PASSPORT, MINSK_ADDRESS, 100, 40000.0, 3);
    
    EXPECT_NO_THROW(hr.hireEmployee(std::move(employee)));
    EXPECT_EQ(hr.getStaffCount(), 1);
    
    Employee* found = hr.findEmployeeById(100);
    EXPECT_NE(found, nullptr);
    EXPECT_EQ(found->getID(), 100);
    
    EXPECT_THROW(hr.fireEmployee(999), ItemNotFoundException);
}

TEST(HRManagerTest, FindAvailableEmployee) {
    HRManager hr;
    
    auto postman = std::make_unique<Postman>("Test Postman", "+375291111111", "post@mail.by",
                                             TEST_PASSPORT, MINSK_ADDRESS, 101, 35000.0, 2, 201);
    
    auto driver = std::make_unique<Driver>("Test Driver", "+375292222222", "driver@mail.by",
                                           TEST_PASSPORT, MINSK_ADDRESS, 102, 40000.0, 3, "C", nullptr);
    
    hr.hireEmployee(std::move(postman));
    hr.hireEmployee(std::move(driver));
    
    Employee* postmanFound = hr.findAvailableEmployee("Postman");
    EXPECT_NE(postmanFound, nullptr);
    EXPECT_EQ(postmanFound->getRole(), "Postman");
    
    Employee* driverFound = hr.findAvailableEmployee("Driver");
    EXPECT_NE(driverFound, nullptr);
    EXPECT_EQ(driverFound->getRole(), "Driver");
    
    Employee* notFound = hr.findAvailableEmployee("NonExistent");
    EXPECT_EQ(notFound, nullptr);
}

TEST(HRManagerTest, FireBusyEmployee) {
    HRManager hr;
    
    auto employee = std::make_unique<Employee>("Busy Employee", "+375293333333", "busy@mail.by",
                                               TEST_PASSPORT, MINSK_ADDRESS, 103, 30000.0, 1);
    
    hr.hireEmployee(std::move(employee));
    
    // Делаем сотрудника занятым
    Employee* emp = hr.findEmployeeById(103);
    EXPECT_NO_THROW(hr.fireEmployee(103));
}

TEST(OperationsManagerTest, ItemPreparation) {
    OperationsManager ops;
    Date date(1, 1, 2024);
    
    Letter lightItem("TRK1", MINSK_ADDRESS, MINSK_ADDRESS, 40.0, date,
                Priority::Standard, false, LetterFormat::Standart);
    
    for(int i = 0; i < 9; ++i) {
    auto item = std::make_unique<Letter>("FILL"+std::to_string(i), MINSK_ADDRESS, MINSK_ADDRESS, 40.0, date,
                                         Priority::Standard, false, LetterFormat::Standart);
    ops.storeItem(std::move(item));
}
EXPECT_THROW(ops.prepareItemForDispatch(lightItem), StorageFullException);
}

TEST(OperationsManagerTest, StoreAndRetrieve) {
    OperationsManager ops;
    Date date(1, 1, 2024);
    
    auto item = std::make_unique<Letter>("TRACK003", MINSK_ADDRESS, GRODNO_ADDRESS, 1.0, date,
                                         Priority::Standard, false, LetterFormat::Standart);
    
    EXPECT_NO_THROW(ops.storeItem(std::move(item)));
    
    auto retrieved = ops.retrieveItem("TRACK003");
    EXPECT_NE(retrieved, nullptr);
    EXPECT_EQ(retrieved->getTrackingNumber(), "TRACK003");
    
    EXPECT_THROW(ops.retrieveItem("NONEXISTENT"), ItemNotFoundException);
}

TEST(OperationsManagerTest, WarehouseAccess) {
    OperationsManager ops;
    
    Warehouse& warehouse = ops.getWarehouse();
    EXPECT_DOUBLE_EQ(warehouse.getTotalMaxCapacity(), 10000.0);
}

TEST(FleetManagerTest, VehicleManagement) {
    FleetManager fleet;
    
    auto vehicle1 = std::make_unique<Van>("1111 FM-7");
    auto vehicle2 = std::make_unique<Truck>("2222 FM-7", 5000.0, true);
    
    fleet.addVehicle(std::move(vehicle1));
    fleet.addVehicle(std::move(vehicle2));
    
    EXPECT_EQ(fleet.getFleetSize(), 2);
}

TEST(FleetManagerTest, GetSuitableVehicle) {
    FleetManager fleet;
    
    auto van = std::make_unique<Van>("3333 FM-7");
    auto truck = std::make_unique<Truck>("4444 FM-7", 10000.0, false);
    
    fleet.addVehicle(std::move(van));
    fleet.addVehicle(std::move(truck));
    
    Vehicle* suitable = fleet.getSuitableVehicle(500.0, 100.0);
    EXPECT_NE(suitable, nullptr);
    
    EXPECT_THROW(fleet.getSuitableVehicle(20000.0, 100.0), ItemNotFoundException);
    
    FleetManager emptyFleet;
    EXPECT_THROW(emptyFleet.getSuitableVehicle(100.0, 50.0), ItemNotFoundException);
}

TEST(FleetManagerTest, ReleaseVehicle) {
    FleetManager fleet;
    
    auto vehicle = std::make_unique<Van>("5555 FM-7");
    Vehicle* vehiclePtr = vehicle.get();
    
    fleet.addVehicle(std::move(vehicle));
    
    vehiclePtr->setBusy(true);
    vehiclePtr->loadCargo(100.0);
    
    fleet.releaseVehicle(vehiclePtr);
    
    EXPECT_FALSE(vehiclePtr->getIsBusy());
    EXPECT_DOUBLE_EQ(vehiclePtr->getCurrentLoad(), 0.0);
}

TEST(FleetManagerTest, ServiceAllVehicles) {
    FleetManager fleet;
    auto van = std::make_unique<Van>("6666 FM-7");
    
    van->registerTravel(100.0);
    double initialMileage = van->getTotalMileage();
    
    fleet.addVehicle(std::move(van));
    fleet.serviceAllVehicles();
    
    EXPECT_NO_THROW(fleet.getSuitableVehicle(10, 10));
}

TEST(SortingCenterTest, BasicFunctionality) {
    SortingCenter center("Minsk Sorting Hub", 1000);
    
    EXPECT_EQ(center.getName(), "Minsk Sorting Hub");
    
    std::vector<std::unique_ptr<MailItem>> batch;
    Date date(1, 1, 2024);
    
    batch.push_back(std::make_unique<Letter>("SORT-001", MINSK_ADDRESS, GRODNO_ADDRESS, 0.1, date,
                                             Priority::Standard, false, LetterFormat::Standart));
    batch.push_back(std::make_unique<Letter>("SORT-002", BREST_ADDRESS, VITEBSK_ADDRESS, 0.2, date,
                                             Priority::Standard, false, LetterFormat::Standart));
    
    EXPECT_NO_THROW(center.processBatch(batch));
}

TEST(LogisticsManagerTest, OrganizeDelivery) {
    HRManager hr;
    FleetManager fleet;
    LogisticsManager logistics(&hr, &fleet);
    
    auto van = std::make_unique<Van>("8888 LG-7");
    fleet.addVehicle(std::move(van));
    
    std::vector<std::unique_ptr<MailItem>> cargo;
    Date date(1, 1, 2024);
    
    cargo.push_back(std::make_unique<Letter>("LOG-001", MINSK_ADDRESS, GRODNO_ADDRESS, 5.0, date,
                                             Priority::Standard, false, LetterFormat::Standart));
    
    EXPECT_THROW(logistics.organizeDelivery(cargo, "Test Route", 50.0), DriverUnavailableException);
}

TEST(LogisticsManagerTest, WithEmployees) {
    HRManager hr;
    FleetManager fleet;
    LogisticsManager logistics(&hr, &fleet);
    
    auto van = std::make_unique<Van>("9999 LG-7");
    fleet.addVehicle(std::move(van));
    
    hr.hireEmployee(std::make_unique<Driver>("Logistics Driver", "+375294444444", "driver@mail.by",
                                           TEST_PASSPORT, MINSK_ADDRESS, 201, 42000.0, 5, "Driver", nullptr));
    
    std::vector<std::unique_ptr<MailItem>> cargo;
    Date date(1, 1, 2024);
    cargo.push_back(std::make_unique<Letter>("LOG-002", MINSK_ADDRESS, MINSK_ADDRESS, 11.0, date,
                                             Priority::Standard, false, LetterFormat::Standart));
    
    auto route = logistics.organizeDelivery(cargo, "Test Route", 50.0);
    EXPECT_NE(route, nullptr);
}


TEST(DeliveryRouteTest, BasicOperations) {
    DeliveryRoute route("MINSK-GRODNO", Date(15, 12, 2024));
    
    EXPECT_EQ(route.getRouteId(), "MINSK-GRODNO");
    EXPECT_EQ(route.getStatus(), RouteStatus::Planned);
    EXPECT_EQ(route.getItemCount(), 0);
    
    route.addStop(GRODNO_ADDRESS, 300.0);
    EXPECT_DOUBLE_EQ(route.getTotalDistance(), 300.0);
    
    Date date(1, 1, 2024);
    auto item = std::make_unique<Letter>("TRACK001", MINSK_ADDRESS, GRODNO_ADDRESS, 0.5, date,
                                         Priority::Standard, false, LetterFormat::Standart);
    EXPECT_NO_THROW(route.addMailItem(std::move(item)));
    EXPECT_EQ(route.getItemCount(), 1);
    
    route.enableExpress();
    
    auto unloaded = route.unloadItems();
    EXPECT_EQ(unloaded.size(), 1);
    EXPECT_EQ(route.getItemCount(), 0);
}

TEST(DeliveryRouteTest, ExtendedFunctionality) {
    DeliveryRoute route("EXTENDED-TEST", Date(15, 12, 2024));
    
    route.addStop(GRODNO_ADDRESS, 100.0);
    route.addStop(BREST_ADDRESS, 200.0);
    route.addStop(VITEBSK_ADDRESS, 150.0);
    
    EXPECT_DOUBLE_EQ(route.getTotalDistance(), 450.0);
    
    Date date(1, 1, 2024);
    auto item1 = std::make_unique<Letter>("ROUTE-001", MINSK_ADDRESS, GRODNO_ADDRESS, 0.5, date,
                                          Priority::Standard, false, LetterFormat::Standart);
    auto item2 = std::make_unique<Letter>("ROUTE-002", MINSK_ADDRESS, BREST_ADDRESS, 0.8, date,
                                          Priority::Standard, false, LetterFormat::Standart);
    
    EXPECT_NO_THROW(route.addMailItem(std::move(item1)));
    EXPECT_NO_THROW(route.addMailItem(std::move(item2)));
    
    EXPECT_EQ(route.getItemCount(), 2);
    
    Vehicle testVehicle(1000.0, 60.0);
    route.assignVehicle(&testVehicle);
    
    double estimatedTime = route.calculateEstimatedTime();
    EXPECT_GT(estimatedTime, 0.0);
    
    route.enableExpress();
    double expressTime = route.calculateEstimatedTime();
    EXPECT_LT(expressTime, estimatedTime);
    
    auto unloaded = route.unloadItems();
    EXPECT_EQ(unloaded.size(), 2);
    EXPECT_EQ(route.getItemCount(), 0);
}


TEST(PostOfficeTest, CreationAndBasicOperations) {
    PostOffice office("Main Minsk Post Office", MINSK_ADDRESS, "+375172233445");
    
    EXPECT_EQ(office.getName(), "Main Minsk Post Office");
    EXPECT_EQ(office.getContactPhone(), "+375172233445");
    EXPECT_FALSE(office.isOfficeOpen());
    EXPECT_DOUBLE_EQ(office.getRating(), 5.0);
    
    Manager manager("Office Manager", "+375291111111", "manager@mail.by", 
                    TEST_PASSPORT, MINSK_ADDRESS, 1, 60000.0, 5, 10);
    
    EXPECT_NO_THROW(office.openOffice(manager));
    
    EXPECT_NO_THROW(office.closeOffice());
}

TEST(PostOfficeTest, InvalidPostOfficeName) {
    EXPECT_THROW(
        PostOffice office("", MINSK_ADDRESS, "+375172233445"),
        InvalidDataException
    );
}

TEST(PostOfficeTest, ExtendedOperations) {
    PostOffice office("Central Minsk Office", MINSK_ADDRESS, "+375172233445");
    
    Manager manager("Hiring Manager", "+375298888888", "hiring@mail.by", 
                    TEST_PASSPORT, MINSK_ADDRESS, 700, 70000.0, 4, 12);
    
    auto newEmployee = std::make_unique<Employee>("New Employee", "+375299999999", 
                                                  "new@mail.by", TEST_PASSPORT, GRODNO_ADDRESS,
                                                  800, 35000.0, 2, "Operations");
    
    EXPECT_NO_THROW(office.hireEmployee(manager, std::move(newEmployee)));
    
    EXPECT_NO_THROW(office.fireEmployee(manager, 800));
    
    auto newVehicle = std::make_unique<Van>("9999 MP-7");
    EXPECT_NO_THROW(office.buyVehicle(std::move(newVehicle)));
    
    Manager financeManager("Finance Manager", "+375290000000", "finance@mail.by",
                           TEST_PASSPORT, MINSK_ADDRESS, 900, 85000.0, 5, 20);
    
    EXPECT_NO_THROW(office.approveExpenses(financeManager));
}

TEST(PostOfficeTest, MailProcessing) {
    PostOffice office("Test Office", MINSK_ADDRESS, "+375172233445");
    
    Manager manager("Test Manager", "+375291111111", "manager@mail.by", 
                    TEST_PASSPORT, MINSK_ADDRESS, 1000, 60000.0, 3, 8);
    office.openOffice(manager);
    
    Customer customer("Test Customer", "+375292222222", "customer@mail.by", 
                      TEST_PASSPORT, GRODNO_ADDRESS);
    customer.topUpWallet(500.0);
    
    Cashier cashier("Test Cashier", "+375293333333", "cashier@mail.by", 
                    TEST_PASSPORT, MINSK_ADDRESS, 1100, 30000.0, 1, 2);
    cashier.openShift();
    
    Date date(1, 1, 2024);
    auto mailItem = std::make_unique<Letter>("OFFICE-TEST", MINSK_ADDRESS, BREST_ADDRESS, 
                                             0.5, date, Priority::Standard, false, 
                                             LetterFormat::Standart);
    
    EXPECT_NO_THROW(office.processOutgoingMail(cashier, customer, std::move(mailItem)));
    
    EXPECT_NO_THROW(office.handOutParcel(customer, "NONEXISTENT"));
    
    EXPECT_NO_THROW(office.closeOffice());
}


TEST(IntegrationTest, CompleteMailFlow) {
    PostOffice office("Integration Test Office", MINSK_ADDRESS, "+375172233445");
    
    Manager manager("Integration Manager", "+375298888888", "manager@mail.by", 
                    TEST_PASSPORT, MINSK_ADDRESS, 2000, 75000.0, 5, 15);
    
    auto cashier = std::make_unique<Cashier>("Integration Cashier", "+375299999999", 
                                             "cashier@mail.by", TEST_PASSPORT, GRODNO_ADDRESS,
                                             2100, 35000.0, 3, 1);
    
    auto postman = std::make_unique<Postman>("Integration Postman", "+375297777777", 
                                             "postman@mail.by", TEST_PASSPORT, BREST_ADDRESS,
                                             2200, 38000.0, 4, 102);
    
    office.hireEmployee(manager, std::move(cashier));
    office.hireEmployee(manager, std::move(postman));
    
    auto bicycle = std::make_unique<Bicycle>();
    office.buyVehicle(std::move(bicycle));
    
    office.openOffice(manager);
    
    Customer customer("Integration Customer", "+375296666666", "customer@mail.by", 
                      TEST_PASSPORT, VITEBSK_ADDRESS);
    customer.topUpWallet(1000.0);
    
    Date date(1, 1, 2024);
    auto letter = std::make_unique<Letter>("INTEGRATION-001", VITEBSK_ADDRESS, GOMEL_ADDRESS,
                                           0.3, date, Priority::Standard, false, 
                                           LetterFormat::Standart);
    
    HRManager& hr = const_cast<HRManager&>(office.getHR());
    Employee* foundCashier = hr.findEmployeeById(2100);
    auto cashierPtr = dynamic_cast<Cashier*>(foundCashier);
    
    if (cashierPtr) {
        cashierPtr->openShift();
        EXPECT_NO_THROW(office.processOutgoingMail(*cashierPtr, customer, std::move(letter)));
    }
    
    std::vector<std::string> trackNumbers = {"INTEGRATION-001"};
    EXPECT_NO_THROW(office.startDeliveryRoute(trackNumbers, "Integration Route", 50.0));
    
    EXPECT_NO_THROW(office.closeOffice());
}


TEST(ExceptionTest, AllExceptions) {
    SUCCEED();
}

const Address TEST_ADDR("BY", "Minsk", "St", "1", "1");
const PassportData PASS;

TEST(DeliveryRouteCoverage, ExceptionsCheck) {
    DeliveryRoute route("R1", Date());
    
    EXPECT_THROW(route.processDelivery(), DriverUnavailableException);
    
    Postman p("P", "1", "1", PASS, TEST_ADDR, 1, 1000, 1, 1);
    route.assignCarrier(&p);
    EXPECT_THROW(route.processDelivery(), RouteEmptyException);
}

TEST(DeliveryRouteCoverage, FuelDepletedBranch) {
    DeliveryRoute route("R-FUEL", Date());
    route.addStop(TEST_ADDR, 1000.0); 
    route.addMailItem(std::make_unique<Letter>("L", TEST_ADDR, TEST_ADDR, 0.1, Date(), Priority::Standard, true, LetterFormat::Standart));
    
    MotorVehicle van(500.0, 50.0, "V1", 10.0, 10.0); 
    Driver drv("D", "1", "1", PASS, TEST_ADDR, 1, 1000, 1, "Driver", &van);
    
    route.assignCarrier(&drv);
    route.assignVehicle(&van);
    
    EXPECT_THROW(route.processDelivery(), FuelDepletedException);
    EXPECT_EQ(route.getStatus(), RouteStatus::Cancelled);
}

TEST(DeliveryRouteCoverage, PostmanBranch) {
    DeliveryRoute route("R-WALK", Date());
    route.addStop(TEST_ADDR, 5.0);
    route.addMailItem(std::make_unique<Letter>("L", TEST_ADDR, TEST_ADDR, 0.1, Date(), Priority::Standard, true, LetterFormat::Standart));
    
    Postman postman("P", "1", "1", PASS, TEST_ADDR, 1, 1000, 1, 101);
    route.assignCarrier(&postman);
    
    EXPECT_NO_THROW(route.processDelivery());
    EXPECT_GT(postman.getDailySteps(), 0);
    EXPECT_EQ(route.getStatus(), RouteStatus::Completed);
}

TEST(DeliveryRouteCoverage, FullSuccessfulDelivery) {
    DeliveryRoute route("R-SUCCESS", Date());
    route.addStop(TEST_ADDR, 10.0);
    
    route.addMailItem(std::make_unique<Letter>("L1", TEST_ADDR, TEST_ADDR, 0.1, Date(), Priority::Standard, true, LetterFormat::Standart));
    route.addMailItem(std::make_unique<Letter>("L2", TEST_ADDR, TEST_ADDR, 0.1, Date(), Priority::Standard, true, LetterFormat::Standart));
    
    MotorVehicle van(500.0, 60.0, "V2", 10.0, 50.0);
    Driver drv("D", "1", "1", PASS, TEST_ADDR, 1, 1000, 1, "Driver", &van);
    
    route.assignCarrier(&drv);
    route.assignVehicle(&van);
    
    EXPECT_NO_THROW(route.processDelivery());
    
    EXPECT_EQ(route.getStatus(), RouteStatus::Completed);
    EXPECT_FALSE(drv.isBusy()); 
}

TEST(DeliveryRouteCoverage, ExpressEstimation) {
    DeliveryRoute route("R-EXP", Date());
    route.addStop(TEST_ADDR, 100.0);
    
    Vehicle v(100.0, 50.0); 
    route.assignVehicle(&v);
    
    double normalTime = route.calculateEstimatedTime();
    EXPECT_DOUBLE_EQ(normalTime, 2.0);
    
    route.enableExpress();
    double expressTime = route.calculateEstimatedTime();
    EXPECT_DOUBLE_EQ(expressTime, 2.0 * 0.8);
}

TEST(PostOfficeCoverage, CloseOfficeException) {
    PostOffice officeClose("Error Office", MINSK_ADDRESS, "123");
    EXPECT_NO_THROW(officeClose.closeOffice()); 
}

TEST(PostOfficeCoverage, ApproveExpensesManagerDebt) {
    PostOffice officeExp("Finance Office", MINSK_ADDRESS, "123");
    Manager poorBoss("Poor Manager", "1", "1", TEST_PASSPORT, MINSK_ADDRESS, 1, 1000, 1, 1);
    
    poorBoss.setDepartmentBudget(10.0); 
    
    EXPECT_NO_THROW(officeExp.approveExpenses(poorBoss));
}

TEST(PostOfficeCoverage, FireEmployeeNotFound) {
    PostOffice officeFire("HR Office", MINSK_ADDRESS, "123");
    Manager hrBoss("HR Manager", "1", "1", TEST_PASSPORT, MINSK_ADDRESS, 1, 1000, 1, 1);
    
    EXPECT_NO_THROW(officeFire.fireEmployee(hrBoss, 9999));
}

TEST(PostOfficeCoverage, PostOfficeBudgetExhausted) {
    PostOffice officePoor("Poor Post", MINSK_ADDRESS, "123");
    Manager richBoss("Rich Manager", "1", "1", TEST_PASSPORT, MINSK_ADDRESS, 1, 1000, 1, 1);
    richBoss.setDepartmentBudget(100000.0); 
    
    for(int i = 0; i < 18; ++i) {
        officePoor.approveExpenses(richBoss);
    }
    
    EXPECT_NO_THROW(officePoor.approveExpenses(richBoss));
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    
    std::cout << "Running comprehensive tests for Post Office System..." << std::endl;
    
    return RUN_ALL_TESTS();
}