#include <iostream>
#include <string>
using namespace std;

class Base
{
public:
  int people_on_base;
  int vehicles_on_base;
  double petrol_on_base;
  double goods_on_base;

  Base(int people, int vehicles, double petrol, double goods)
  {
    people_on_base = people;
    if (people_on_base < 0)
      people_on_base = 0;

    vehicles_on_base = vehicles;
    if (vehicles_on_base < 0)
      vehicles_on_base = 0;

    petrol_on_base = petrol;
    if (petrol_on_base < 0)
      petrol_on_base = 0.0;

    goods_on_base = goods;
    if (goods_on_base < 0)
      goods_on_base = 0.0;
  }

  void addPeople(int cnt)
  {
    if (cnt > 0)
      people_on_base += cnt;
  }

  void addVehicles(int cnt)
  {
    if (cnt > 0)
      vehicles_on_base += cnt;
  }

  void addPetrol(double vol)
  {
    if (vol > 0.0)
      petrol_on_base += vol;
  }

  void addGoods(double wt)
  {
    if (wt > 0.0)
      goods_on_base += wt;
  }

  int takePeople(int cnt)
  {
    if (cnt > people_on_base)
      cnt = people_on_base;
    people_on_base -= cnt;
    return cnt;
  }

  double takePetrol(double vol)
  {
    if (vol > petrol_on_base)
      vol = petrol_on_base;
    petrol_on_base -= vol;
    return vol;
  }

  double takeGoods(double wt)
  {
    if (wt > goods_on_base)
      wt = goods_on_base;
    goods_on_base -= wt;
    return wt;
  }

  void printStatus()
  {
    cout << "People: " << people_on_base << ", Vehicles: " << vehicles_on_base
         << ", Petrol: " << petrol_on_base << " L"
         << ", Goods: " << goods_on_base << " t" << endl;
  }
};

class Vehicle
{
protected:
  double petrol_amount;
  double tank_volume;
  string name;
  Base *base;

public:
  Vehicle(Base *b, double petrol, double tank, string n)
  {
    base = b;
    petrol_amount = petrol;
    if (petrol_amount < 0)
      petrol_amount = 0.0;
    tank_volume = tank;
    if (tank_volume < 0)
      tank_volume = 0.0;
    name = n;
  }

  void arrive()
  {
    base->addVehicles(1);
    base->addPeople(1);
    cout << name << " arrived\n";
  }

  bool leave()
  {
    if (base->people_on_base <= 0)
    {
      cout << name << " cannot leave: no people on base\n";
      return false;
    }
    double need = tank_volume - petrol_amount;
    if (need < 0)
      need = 0;
    if (base->petrol_on_base < need)
    {
      cout << name << " cannot leave: not enough petrol on base\n";
      return false;
    }
    double taken = base->takePetrol(need);
    petrol_amount += taken;
    base->vehicles_on_base -= 1;
    base->people_on_base -= 1;
    cout << name << " left, filled " << taken << " L\n";
    return true;
  }
};

class Bus : public Vehicle
{
  int people;
  int max_people;

public:
  Bus(Base *b, int p, int maxp, double petrol, double tank, string n)
      : Vehicle(b, petrol, tank, n)
  {
    people = p;
    max_people = maxp;
  }

  void arrive()
  {
    base->addPeople(people + 1);
    people = 0;
    base->addVehicles(1);
    cout << name << " bus arrived\n";
  }

  bool leave()
  {
    if (base->people_on_base <= 0)
    {
      cout << name << " bus cannot leave: no people on base\n";
      return false;
    }
    double need = tank_volume - petrol_amount;
    if (need < 0)
      need = 0;
    if (base->petrol_on_base < need)
    {
      cout << name << " bus cannot leave: not enough petrol\n";
      return false;
    }
    double taken = base->takePetrol(need);
    petrol_amount += taken;

    int available = base->people_on_base - 1;
    if (available < 0)
      available = 0;
    int passengers = max_people;
    if (available < max_people)
      passengers = available;

    base->takePeople(1 + passengers);
    people = passengers;
    base->vehicles_on_base -= 1;

    cout << name << " bus left with " << passengers << " passengers and filled " << taken << " L\n";
    return true;
  }
};

class Truck : public Vehicle
{
  double load;
  double max_load;

public:
  Truck(Base *b, double l, double maxl, double petrol, double tank, string n)
      : Vehicle(b, petrol, tank, n)
  {
    load = l;
    max_load = maxl;
  }

  void arrive()
  {
    base->addGoods(load);
    load = 0;
    base->addPeople(1);
    base->addVehicles(1);
    cout << name << " truck arrived\n";
  }

  bool leave()
  {
    if (base->people_on_base <= 0)
    {
      cout << name << " truck cannot leave: no people\n";
      return false;
    }
    double need = tank_volume - petrol_amount;
    if (need < 0)
      need = 0;
    if (base->petrol_on_base < need)
    {
      cout << name << " truck cannot leave: not enough petrol\n";
      return false;
    }
    double taken = base->takePetrol(need);
    petrol_amount += taken;

    double to_take = max_load;
    if (base->goods_on_base < max_load)
      to_take = base->goods_on_base;
    load = base->takeGoods(to_take);

    base->vehicles_on_base -= 1;
    base->people_on_base -= 1;

    cout << name << " truck left with " << load << " t and filled " << taken << " L\n";
    return true;
  }
};

int main()
{
  Base base(10, 2, 500, 20);

  Vehicle car(&base, 10, 60, "Car-A");
  Bus bus(&base, 5, 30, 20, 200, "Bus-1");
  Truck truck(&base, 3.5, 10, 50, 300, "T-1");

  cout << "Initial status:\n";
  base.printStatus();

  car.arrive();
  bus.arrive();
  truck.arrive();

  cout << "\nAfter arrivals:\n";
  base.printStatus();

  cout << "\nAttempt to leave:\n";
  car.leave();
  bus.leave();
  truck.leave();

  cout << "\nFinal status:\n";
  base.printStatus();

  return 0;
}
