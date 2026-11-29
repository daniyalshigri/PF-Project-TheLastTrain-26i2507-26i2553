#include "logger.h"
#include "util.h"
#include <fstream>
#include <iostream>
using namespace std;

void writeGameSummaryReport(const char* filename,
                            int score, int remainingEnergy, int remainingTime,
                            const bool objectives[NUM_OBJECTIVES], bool victory)
                            {

                     ofstream file(filename);
                        if(!file.is_open())
                        {
                            cout<<"Cannot Open the file. "<<endl;
                            return ;
                        }

                        file<<"THE LAST TRAIN - GAME SUMMARY"<<endl;
                        if(victory)
                        {
                            file<<"RESULT   :    VICTORY"<<endl;
                        }
                        else
                        {
                            file<<"RESULT   :    DEFEAT"<<endl;
                        }
                        file<<"Final Score      : "<<score<<endl;
                        file<<"Remaining Energy : "<<remainingEnergy<<endl;
                        file<<"Remaining Time   : "<<remainingTime<<endl;
                        file<<"Objectives : "<<endl;
                        for(int i=0; i<NUM_OBJECTIVES; i++)
                        {
                            file<<"Objective "<<i+1<<": ";
                            if(objectives[i])
                            {
                                file<<"DONE"<<endl;

                            }
                            else
                            {
                            file<<"NOT DONE"<<endl;
                            }
                        }
                        file.close();
                    }

bool saveGameStateToFile(const char* filename,
                         int playerFloor, int playerRoom,
                         int energy, int time, int score,
                         const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                         const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                         const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
                         {
                            ofstream file(filename);
                        if(!file.is_open())
                        {
                            cout<<"Cannot Open the file. "<<endl;
                            return  false;
                        }
                        file<<playerFloor<<endl;
                        file<<playerRoom<<endl;
                        file<<energy<<endl;
                        file<<time<<endl;
                        file<<score<<endl;
                        file<<emergencyTripsLeft<<endl;
                        file<<inventoryCount<<endl;

                        for(int i=0; i<inventoryCount; i++)
                        {
                            file<<inventory[i]<<endl;
                        }
                        for(int i=0; i<NUM_OBJECTIVES; i++)
                        {
                                file<<objectives[i]<<endl;      
                        }

                        for( int floor=0; floor<NUM_FLOORS;floor++)
                        {
                            for(int room=0; room<ROOMS_PER_FLOOR ;room++)
                            {
                                file<<entityCounts[floor][room]<<endl;
                               for(int k=0; k<entityCounts[floor][room]; k++)
                               {
                                   file<<roomEntities[floor][room][k]<<endl;
                             }

                            }
                        }
                        file.close();
                        return true;
                         }   
                         
                    
 bool loadGameStateFromFile(const char* filename,
                           int& playerFloor, int& playerRoom,
                           int& energy, int& time, int& score,
                           char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])                      
             {


                            ifstream file(filename);
                        if(!file.is_open())
                        {
                            cout<<"Cannot Open the file. "<<endl;
                            return  false;
                        }
                        file>>playerFloor;
                        file>>playerRoom;
                        if(playerFloor<1 || playerFloor>NUM_FLOORS || playerRoom<1 || playerRoom>ROOMS_PER_FLOOR)
                           {
                               return false;
                        }
                        file>>energy;
                        file>>time;
                        file>>score;
                        file>>emergencyTripsLeft;
                        file>>inventoryCount;
                        
                        if(inventoryCount>=0 &&inventoryCount<=MAX_INVENTORY_CAPACITY)
                        {
                        for(int i=0; i<inventoryCount; i++)
                        {
                            file>>inventory[i];
                        }
                    }
                    else
                    {
                        return false;
                    }
                        for(int i=0; i<NUM_OBJECTIVES; i++)
                        {
                                file>>objectives[i];      
                        }
                    
                        for( int floor=0; floor<NUM_FLOORS;floor++)
                        {
                            for(int room=0; room<ROOMS_PER_FLOOR ;room++)
                            {
                                file>>entityCounts[floor][room];
                                if(entityCounts[floor][room]<0 || entityCounts[floor][room]>MAX_ENTITIES_PER_ROOM)
                                        {
                                       return false;
                                        }
                                       
                               for(int k=0; k<entityCounts[floor][room]; k++)
                               {
                                   file>>roomEntities[floor][room][k];
                             }
                             for(int k=entityCounts[floor][room]; k<MAX_ENTITIES_PER_ROOM; k++)
                                    {
                                 roomEntities[floor][room][k]=ENT_NONE;
                                  
                                }

                            }
                        }
                        if(!file)
                        {
                            return false;
                        }
                        file.close();
                        return true;
                         }   
                                         
// File persistence for savegame.txt and game_summary.txt using primitive variables
