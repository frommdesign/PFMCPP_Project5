/*
Project 5: Part 1 / 4
 video Chapter 2 - Part 12

 Create a branch named Part1

Purpose:  This project continues developing Project3.
       you will learn how to take code from existing projects and migrate only what you need to new projects
       you will learn how to write code that doesn't leak as well as how to refactor. 

NOTE: there are 2 sets of instructions:
       One for if you completed project 3
       One for if you skipped project 3.

 Destructors

===============================================================     
 If you completed Project 3:
 
 1) Copy 3 of your user-defined types (the ones with constructors and for()/while() loops from Project 3) here
    Choose the classes that contained nested classes.  Include the nested classes when you copy them over.

 2) move all of your implementations of all functions to OUTSIDE of the class.

 3) add destructors
        make the destructors do something like print out the name of the class.
===============================================================
If you skipped Project 3:
write 3 UDTs below that EACH have: 
        5 member variables
            the member variable names and types should be relevant to the work the UDT will perform.
            pick properties that can be represented with 'int float double bool char std::string'
        3 member functions with an arbitrary number of parameters
            give some of those parameters default values.
        constructors that initialize some of these member variables
            the remaining member variables should be initialized in-class
        for() or while() loops that modify member variables
 1) 2 of your 3 UDTs need to have a nested UDT.
    this nested UDT should fulfill the same requirements as above:
        5 member variables  
        3 member functions
        constructors and loops.
        
 2) Define your implementations of all functions OUTSIDE of the class. 
 NO IN-CLASS IMPLEMENTATION ALLOWED
 3) add destructors to all of your UDTs
        make the destructors do something like print out the name of the class.
===============================================================

 4) add 2 new UDTs that use only the types you copied above as member variables.

 5) add 2 member functions that use your member variables to each of these new UDTs

 6) Add constructors and destructors to these 2 new types that do stuff.  
        maybe print out the name of the class being destructed, or call a member function of one of the members.  be creative
 
 7) copy over your main() from the end of Project3 
        get it to compile with the types you copied over.
        remove any code in main() that uses types you didn't copy over.
 
 8) Instantiate your 2 UDT's from step 4) in the main() function at the bottom.
       call their member functions.
 
 9) After you finish, click the [run] button.  Clear up any errors or warnings as best you can.

 you can resolve any [-Wdeprecated] warnings by adding -Wno-deprecated to list of compiler arguments in the .replit file. all of the "-Wno" in that file are compiler arguments.
 You can resolve any [-Wpadded] warnings by adding -Wno-padded to the list of compiler arguments in the .replit file. all of the "-Wno" in that file are compiler arguments.

 Ignore the Atomic.h and LeakedObjectDetector.h files for now.
 You will use those in Part 3 of this project.

 */

/*
 copied UDT 1:
 */

struct Train
{
    bool running = false;
    float ticketPrice = 0.f;
    int stopsRemaining = 0;
    int speed = 0;
    int numCars = 0;

    void leaveStation();
    void updateTicketPrice(int boardingStopNumber, int unboardingStopNumber);
    void updateNumCars(int numCarsAdded = 0, int numCarsRemoved = 0);

    Train();
    ~Train();

    struct Car
    {
        int number = 0;
        bool firstClass = false;
        bool atCapacity = false;
        int capacity = 0;
        int numPassengers = 0;

        void connect();
        void disconnect();
        void updateNumPassengers(int passengersBoarding, int passengersUnboarding);

        Car();
        ~Car();
    }
}

Train::Train() : 
ticketPrice(49.99f), 
stopsRemaining(11), 
numCars(8)
{}

Train::~Train()
{
    std::cout << "Train destructor called" << std::endl;
}

void Train::leaveStation()
{
    running = true;
    speed = 0;
    while(speed < 70)
    {
        speed += 5;
    }
}

void Train::updateTicketPrice(int boardingStopNumber, int unboardingStopNumber)
{
    int stops = boardingStopNumber - unboardingStopNumber;
    if (stops > 0)
    {
        ticketPrice = stops * 2.5f;
    }
}

void Train::updateNumCars(int numCarsAdded, int numCarsRemoved)
{
    numCars += numCarsAdded;
    numCars -= numCarsRemoved;
}

Train::Car::Car()
{
    number = 0;
    firstClass = false;
    atCapacity = false;
    capacity = 0;
    numPassengers = 0;
}

Train::Car::~Car()
{
    std::cout << "Train::Car destructor called" << std::endl;
}

void Train::Car::connect(int carNumber, bool carFirstClass)
{
    atCapacity = false;
    capacity = 80;
    number = carNumber;
    firstClass = carFirstClass;
}

void Train::Car::disconnect()
{
    while (numPassengers > 0)
    {
        --numPassengers;
    }
    std::cout << "\t All passengers exited, ready to disconnect." << std::endl;
}

void Train::Car::updateNumPassengers(int passengersBoarding, int passengersUnboarding)
{
    numPassengers -= passengersUnboarding;
    if(numPassengers < capacity)
    {
        atCapacity = false;
    }
    for (int i = 0; i < passengersBoarding; ++i)
    {
        if (numPassengers < capacity)
        {
            ++numPassengers;
        }
        else 
        {
            atCapacity = true;
            int remainingPassengers = passengersBoarding - (i + 1);
            std::cout << "\t This car is full, " << remainingPassengers << " passengers remaining.\n";
            break;
        }
    }
}


/*
 copied UDT 2:
 */

struct BasketballTeam
{
    std::string name;
    int numPlayers;
    int gamesPlayed = 0;
    int seasonsPlayed = 0;
    float winPercentage = 0.f;

    void completeGame(bool result);
    void completeSeason();
    void tradePlayer(std::string name);

    BasketballTeam();
    ~BasketballTeam();

    struct BasketballPlayer
    {
        std::string name;
        std::string position;
        float height;
        int points = 0;
        int rebounds = 0;

        void shoot(int points, bool madeBasket);
        void rebound();
        void pass();

        BasketballPlayer();
        ~BasketballPlayer();
    }
}

BasketballTeam::BasketballTeam()
{
    name = "";
    numPlayers = 0;
    gamesPlayed = 0;
    seasonsPlayed = 0;
    winPercentage = 0.0f;
}

BasketballTeam::~BasketballTeam()
{
    std::cout << "BasketballTeam destructor called" << std::endl;
}

void BasketballTeam::completeGame(bool result)
{
    ++gamesPlayed;
    if (result)
    {
        winPercentage = (winPercentage * (gamesPlayed - 1) + 1.0f) / gamesPlayed;
    }
    else
    {
        winPercentage = (winPercentage * (gamesPlayed - 1)) / gamesPlayed;
    }
}

void BasketballTeam::completeSeason()
{
    ++seasonsPlayed;
    gamesPlayed = 0;
    std::cout << "Season complete with a win percentage of: " << winPercentage * 10.f << "%" std::endl;
}

void BasketballTeam::tradePlayer(std::string playerName)
{
    --numPlayers;
    std::cout << playerName << " has been traded!" std::endl;
}

BasketballTeam::BasketballPlayer::BasketballPlayer()
{
    name = "";
    position = "";
    height = 0.0f;
    points = 0;
    rebounds = 0;
}

BasketballTeam::BasketballPlayer::~BasketballPlayer()
{
    std::cout << "BasketballTeam::BasketballPlayer destructor called" << std::endl;
}

void BasketballTeam::BasketballPlayer::shoot(int pointsScored, bool madeBasket)
{
    for (int i = 0; i < pointsScored; ++i)
    {
        if (madeBasket)
        {
            ++points;
        }
    }
}

void BasketballTeam::BasketballPlayer::rebound()
{
    ++rebounds;
}

void BasketballTeam::BasketballPlayer::pass()
{
    std::cout << "Player passed the basketball!" << std::endl;
}

/*
 copied UDT 3:
 */
struct Resturant
{
    std::string address;
    int availableTables = 0;
    int servers = 0;
    int totalOrders = 0;
    bool open = false;

    void openKitchen();
    void closeKitchen();
    void checkAvailabilty(int groupSize);

    Resturant();
    ~Resturant();

    struct Table
    {
        int seats = 0;
        int guests = 0;
        bool orderPlaced = false;
        bool available = true;
        float totalBill;
        
        void placeOrder();
        void payBill(float totalPaid);
        void leave();

        Table();
        ~Table();
    }

}

Resturant::Resturant()
{
    address = "";
    availableTables = 0;
    servers = 0;
    totalOrders = 0;
    open = false;
}

Resturant::~Resturant()
{
    std::cout << "Resturant destructor called" << std::endl;
}

void Resturant::openKitchen()
{
    open = true;
    availableTables = 0;
    for (int i = 0; i < 12; ++i)
    {
        ++availableTables;
    }
    std::cout << "All 12 tables are ready for service" << std::endl;
}

void Resturant::closeKitchen()
{
    open = false;
    while (availableTables > 0)
    {
        --availableTables;
    }
    std::cout << "All tables are cleaned" << std::endl;
}

void Resturant::checkAvailabilty(int groupSize)
{
    // tables fit a max of 8 guests
    int tablesNeeded = groupSize / 8;
    if (tablesNeeded > availableTables)
    {
        std::cout << "Tables are full, please check back in a few minutes" << std::endl;
    }
    else 
    {
        for (int i = 0; i < tablesNeeded; ++i)
        {
            --availableTables;
        }
    }
}

Resturant::Table::Table()
{
    seats = 8;
    guests = 0;
    orderPlaced = false;
    available = true;
    totalBill = 0.0f;
}

Resturant::Table::~Table()
{
    std::cout << "Resturant::Table destructor called" << std::endl;
}

void Resturant::Table::placeOrder()
{
    orderPlaced = true;
    for (int i = 0; i < guests; ++i)
    {
        totalBill += 19.99f;
    }
}

void Resturant::Table::payBill(float totalPaid)
{
    if(totalPaid < totalBill)
    {
        std::cout << "Bill not paid" << std::endl;
    }
    else 
    {
        float change = totalBill - totalPaid;
        std::cout << "Bill paid! Here's $" << change << " in change" << std::endl;
        orderPlaced = false;
        totalBill = 0.0f;
    }
}

void Resturant::Table::leave()
{
    available = true;
    guests = 0;
}

/*
 new UDT 4:
 with 2 member functions
 */

struct TrainStation
{
    Train currentTrain;
    Resturant stationCafe;

    void announceDeparture();
    void servePassengers();
    
    TrainStation();
    ~TrainStation();
}

TrainStation::TrainStation()
{
    currentTrain.numCars = 5;
    stationCafe.availableTables = 8;
}

TrainStation::~TrainStation()
{
    std::cout << "TrainStation destructor called" << std::endl;
    stationCafe.closeKitchen();
}

void TrainStation::announceDeparture()
{
    for(int i = 5; i > 0; ++i)
    {
        std::cout << "Next train departing in " << i << " minutes!" << std::endl;
    }
    std::cout << "Train now departing the station!" << std::endl;
    currentTrain.leaveStation();
}

void TrainStation::servePassengers()
{
  stationCafe.openKitchen();
  stationCafe.checkAvailabilty(4);
}

/*
 new UDT 5:
 with 2 member functions
 */

struct Arena
{
    BasketballTeam homeTeam;
    BasketballTeam visitingTeam;
    Resturant courtsideLounge;
    Resturant concessionStand; 

    void startGame();
    void serveFans();

    Arena();
    ~Arena();
}

Arena::Arena()
{
    homeTeam.name = "Wolves";
    visitingTeam.name = "Eagles";
    courtsideLounge.availableTables = 5;
    concessionStand.availableTables = 10;
}

Arena::~Arena()
{
    std::cout << "Arena destructor called" << std::endl;
    courtsideLounge.closeKitchen();
    concessionStand.closeKitchen();
}

void Arena::startGame()
{
    std::cout << "Game started!" << std::endl;
    courtsideLounge.openKitchen();
    concessionStand.openKitchen();
}

void Arena::serveFans()
{
    courtsideLounge.checkAvailabilty(2);
    concessionStand.checkAvailabilty(6);
}

/*
 MAKE SURE YOU ARE NOT ON THE MASTER BRANCH

 Commit your changes by clicking on the Source Control panel on the left, entering a message, and click [Commit and push].
 
 If you didn't already: 
    Make a pull request after you make your first commit
    pin the pull request link and this repl.it link to our DM thread in a single message.

 send me a DM to review your pull request when the project is ready for review.

 Wait for my code review.
 */

#include <iostream>

int main()
{
    // Train
    Train train;
    train.running = false;
    train.ticketPrice = 15.50f;
    train.stopsRemaining = 5;
    train.speed = 0;
    train.numCars = 3;

    std::cout << "train before leaving station - speed: " << train.speed
            << ", running: " << (train.running ? "Yes" : "No") << std::endl;
    train.leaveStation();
    std::cout << "train after leaving station - speed: " << train.speed
            << ", running: " << (train.running ? "Yes" : "No") << std::endl;

    train.updateTicketPrice(10, 5);
    std::cout << "train ticket price after update: $" << train.ticketPrice << std::endl;

    train.updateNumCars(2, 1);
    std::cout << "train number of cars after update: " << train.numCars << std::endl;

    //Basketball team
    BasketballTeam team;
    team.name = "Lakers";
    team.numPlayers = 12;
    team.gamesPlayed = 10;
    team.seasonsPlayed = 1;
    team.winPercentage = 0.6f;

    std::cout << "team: " << team.name
            << " - games played: " << team.gamesPlayed
            << ", win percentage: " << team.winPercentage << std::endl;

    team.completeGame(true);
    team.completeSeason();
    team.tradePlayer("Player X");

    std::cout << "team after operations - games: " << team.gamesPlayed
            << ", seasons: " << team.seasonsPlayed
            << ", players: " << team.numPlayers << std::endl;

    //Resturant
    Resturant restaurant;
    restaurant.address = "123 Main St";
    restaurant.availableTables = 5;
    restaurant.servers = 3;
    restaurant.totalOrders = 0;
    restaurant.open = false;

    std::cout << "restaurant at " << restaurant.address
            << " - open: " << (restaurant.open ? "Yes" : "No")
            << ", available tables: " << restaurant.availableTables << std::endl;

    restaurant.openKitchen();
    restaurant.checkAvailabilty(4);
    restaurant.closeKitchen();

    std::cout << "restaurant after operations - open: " << (restaurant.open ? "Yes" : "No")
            << ", available tables: " << restaurant.availableTables << std::endl;

    //Train Station
    TrainStation station;
    station.nextArrivingTrain.numCars = 6;
    station.stationCafe.address = "Station Platform 1";

    std::cout << "station - train cars: " << station.nextArrivingTrain.numCars
            << ", cafe address: " << station.stationCafe.address << std::endl;

    station.announceArrival();
    station.servePassengers();

    std::cout << "station after operations - train speed: " << station.nextArrivingTrain.speed
            << ", cafe tables: " << station.stationCafe.availableTables << std::endl;

    //Arena
    Arena arena;
    arena.homeTeam.name = "Lakers";
    arena.visitingTeam.name = "Warriors";
    arena.courtsideLounge.address = "Courtside Level";
    arena.concessionStand.address = "Level 3";

    std::cout << "arena - home team: " << arena.homeTeam.name
            << ", visiting team: " << arena.visitingTeam.name << std::endl;

    arena.startGame();
    arena.serveFans();

    std::cout << "arena after operations - home games: " << arena.homeTeam.gamesPlayed
            << ", lounge tables: " << arena.courtsideLounge.availableTables << std::endl;
    
    std::cout << "good to go!" << std::endl;
}
