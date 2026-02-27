// RunManager.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>

using namespace std;

class City {
    private:
        int year;
        int population;
        int grain;
        int land;

        //statistics (for the report assessment)
        int totalStarved;
        int plagueYears;

        int totalPopulationTracked;

    public:
        int getSafeIntInput(const string& message)
        {
            int value;

            while (true)
            {
                cout << message;
                cin >> value;

                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid input. Please enter a number.\n";
                }
                else
                    return value;
            }
        }
        City()
        {
            year = 1;
            population = 100;
            grain = 2800;
            land = 1000;

            totalStarved = 0;
            plagueYears = 0;

            totalPopulationTracked = 0;
        }
        // ================= STATUS =================
        void printStatus() const
        {
            cout << "\n===========================\n";
            cout << "YEAR " << year << endl;
            cout << "POPULATION: " << population << endl;
            cout << "GRAIN: " << grain << endl;
            cout << "LAND: " << land << endl;
            cout << "\n===========================\n";
        }
        // ================= LAND PRICE =================
        int generateLandPrice() const
        {
            //1. Random land price
            return rand() % 10 + 17;
        }

        // ================= BUY / SELL =================
        void buySellLand(int acres, int price)
        {
            int cost = acres * price;

            if (acres > 0 && cost > grain)
            {
                cout << "Not enouth grain to buy land!\n";
                return;
            }

            if (land + acres < 0)
            {
                cout << "You don't have that much land to sell!\n";
                return;
            }

            grain -= cost;
            land += acres;
        }

        void buySellLandPrompt(int price)
        {
            int acres;
            //cout << "How many acres to buy (negative to sell)?";
            //cin >> acres;
            acres = getSafeIntInput("How many acres to buy (negative to sell)? ");
            buySellLand(acres, price);
        }

        // ================= FEED =================
        int feedPeople(int bushels)
        {
            if (bushels > grain)
            {
                cout << "Not enough grain!\n";
                return 0;
            }

            grain -= bushels;

            int peopleFed = bushels / 20;
            int starved = population - peopleFed;

            if (starved < 0)
                starved = 0;

            population -= starved;

            return starved;
        }

        //Feed with over-questing
        int feedPeoplePrompt()
        {
            int bushels;
            //cout << "How many bushels to feed people? ";
            //cin >> bushels;
            bushels = getSafeIntInput("How many bushels to feed people? ");

            int starved = feedPeople(bushels);

            cout << "Starved this year: " << starved << endl;

            return starved;
        }

        // ================= PLANT =================
        void plantLand(int acres)
        {
            if (acres > land)
            {
                cout << "Not enouth land!\n";
                return;
            }

            if (acres > population * 10)
            {
                cout << "Not enogh people to work the land!\n";
                return;
            }
            if (acres * 2 > grain)
            {
                cout << "Not enough grain to plant!\n";
                return;
            }

            grain -= acres * 2;

            int yield = rand() % 6 + 1;
            int harvested = acres * yield;

            cout << "Hravest per acre: " << yield << endl;
            cout << "Total harvested: " << harvested << endl;

            grain += harvested;
        }

        //plant with over-questing
        void plantLandPrompt()
        {
            int acres;
            //cout << "How many acres to plant?\n";
            //cin >> acres;
            acres = getSafeIntInput("How many acres to plant? ");

            plantLand(acres);
        }

        // ================= EVENTS =================

        void ratsEvent()
        {
            //40% chance that rats will eat 10-30% of the grain
            if (rand() % 100 < 40)
            {
                int eaten = grain / 10;
                grain -= eaten;
                cout << "Rats ate " << eaten << " grain!\n";
            }
        }

        void plagueEvent()
        {
            //15% change of plague
            if (rand() % 100 < 15)
            {
                population /= 2;
                plagueYears++;
                cout << " A plague occurred! Population halved!\n";
            }
        }

        void immigrationEvent(int starved)
        {
            // if there was NO famine this year, people come(simple formule)
            if (starved == 0)
            {
                int immigrants = (20 * land + grain) / (100 * population) + 1;
                population += immigrants;
                cout << immigrants << " people imigrated.\n";
            }
        }

        // ================= END YEAR =================
        void endYear(int starvedThisYear)
        {
            totalStarved += starvedThisYear;

            totalPopulationTracked += population;

            //plague
            /*if (rand() % 100 < 15)
            {
                population /= 2;
                plagueYears++;
                cout << " A plague occured! Population halved!\n";
            }*/

            ratsEvent();
            plagueEvent();
            immigrationEvent(starvedThisYear);

            cout << "\n==================================\n";
            cout << "\n    End of Year    " << year << "\n";
            cout << "\n==================================\n";

            year++;
        }

        /*void plague()
        {
            if (rand() % 100 < 15)
            {
                population /= 2;
                cout << "A plague occured! Population halved!\n";
            }
        }

        void nextYear()
        {
            year++;
        }*/

        // ================= CHECKS =================
        bool gameover() const
        {
            return population <= 0;
        }

        bool finished10Years() const
        {
            return year > 10;
        }

        // ================= REPORT =================
        void evaluateRuler() const
        {
            double starvationRate = 0.0;
            if (totalPopulationTracked > 0)
                starvationRate = (double)totalStarved / totalPopulationTracked * 100.0;

            cout << "\n===== RULER EVALUATION =====\n";

            if (starvationRate > 33)
            //double avgStarveRate = (double)totalStarved / totalPopulationTracked;
                cout << "You were overthrown due to femine.\n";
            else if (starvationRate > 10)
                cout << "Your rule was average.\n";
            else
                cout << "Excellent leadership!\n";
        }

        void finalReport() const
        {
            cout << "\n============ FINAL REPORT ===============\n";
            cout << "Years ruled: " << (year - 1) << endl;
            cout << "Final population: " << population << endl;
            cout << "Final grain: " << grain << endl;
            cout << "Final land: " << land << endl;
            cout << "Total starved: " << totalStarved << endl;
            //cout << "Plague happened: " << (plagueHappened ? "Yes" : "No") << endl;
            cout << "Plague years: " << plagueYears << endl;

            double starvationRate = 0.0;
            if (totalPopulationTracked > 0)
                starvationRate = (double)totalStarved / totalPopulationTracked * 100.0;

            starvationRate = (double)totalStarved / totalPopulationTracked * 100.0;
            cout << "Average starvation rate: " << starvationRate << "%\n";

            double landPerPerson = (population > 0) ? (double)land / population : 0;

            cout << "\n==================================\n";
        }

        void saveToFile() const
        {
            ofstream file("Hammurabi_Report.txt");

            if (!file)
            {
                cout << "Error creating file.\n";
                return;
            }

            file << "==== HAMMURABI FINAL REPORT ====\n";
            file << "Years ruled: " << (year - 1) << endl;
            file << "Final population: " << population << endl;
            file << "Final grain: " << grain << endl;
            file << "Final land: " << land << endl;
            file << "Total starved: " << totalStarved << endl;
            file << "Total years: " << plagueYears << endl;

            file.close();

            cout << "Game results saved to Hammurabi_Report.txt\n";
        }
};

int main()
{
    srand((unsigned int) time(0)); //necessarily because without this all random numbers will be the same

    City game;

    cout << R"(

  _    _                                         _     
 | |  | |                                       | |    
 | |__| |  _ _  _  _  _  _   _ _    | |__  
 |  __  |/ _` | '_  _ \| '_  _ \| | | | '_ \  | '_ \ 
 | |  | | (_| | | | | | | | | | | | |_| | | | | | |_) |
 |_|  |_|\__,_|_| |_| |_|_| |_| |_|\__,_|_| |_| |_.__/ 

               HAMMURABI SIMULATION
               Rule wisely for 10 years

)";

    //10 years  board
    //for (int turn = 0; turn < 10; turn++)
    while(!game.finished10Years() && !game.gameover())
    {
        game.printStatus();

        int landPrice = game.generateLandPrice();
        cout << "Land price this year: " << landPrice << " bushes per acre\n";

        //Player's turn
        //Important: we take starved from feedPeoplePrompt inside playTurn.
        //but we need this number for endYear -> let's do the trick
        //call playTurn, but let starved return (or save inside)
        //for simplicity now: do as  below (small edit)

        // --- Manual call to have starvedThisYear ---
        game.buySellLandPrompt(landPrice);
        int starved = game.feedPeoplePrompt();
        game.plantLandPrompt();

        if (game.gameover())
        {
            cout << "All population lost. Game over.\n";
            break;
        }

        game.endYear(starved);

        /*int buy;
        cout << "How many acres to buy (negative to sell)? ";
        cin >> buy;
        game.buySellLand(buy, landPrice);

        int feed;
        cout << "How many bushles to feed people? ";
        cin >> feed;
        int starved = game.feedPeople(feed);

        cout << "Starved this year: " << starved << endl;

        int plant;
        cout << "How many acres to plant? ";
        cin >> plant;
        game.plantLand(plant);

        game.plague();

        if (game.gameover())
        {
            cout << "All population lost. Game Over.\n";
            break;
        }

        game.nextYear();*/
    }

    game.evaluateRuler();
    game.finalReport();
    game.saveToFile();
    cout << "\nSimulation finished.\n";

    return 0;
}
