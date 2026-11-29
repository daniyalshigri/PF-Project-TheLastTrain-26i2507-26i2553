#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include "level.h"
#include <iostream>
using namespace std;


void runSimulation(int& playerFloor, int& playerRoom,
                   int& energy, int& time, int& score,
                   char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                   bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                   char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                   char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                   int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
    {
       
        while(true)
                          {
                            cout<<"Start Floor :"<<endl;                      
                            cin>>playerFloor;
                            cout<<"Start Room :"<<endl;
                            cin>>playerRoom;
                           if (!cin)
                                      {
                                        if(cin.eof())
    {
        return;
    }
    cout << "Invalid input! Enter numbers only." << endl;
    cin.clear();
    cin.ignore(1000, '\n');
    continue;

         }
                         if(validateStartingRoom(playerFloor, playerRoom,
                          horizontalConn))
                          {
                            break;
                          }
                          else
                          {
                            cout<<"Invalid room or floor : try again . "<<endl;
                          }
                        
                          }
        

       
    while(true)
    {
        renderDashboard(playerFloor,playerRoom,energy,time,score,
                     inventory,inventoryCount,
                     emergencyTripsLeft);

        renderRoomDetails(playerFloor,playerRoom,
                       roomEntities,entityCounts[playerFloor-1][playerRoom-1]);
        char Command[MAX_NAME_LEN];
        cout<<"Enter the Command :"<<endl;
        cin>>Command;
        if(!cin ||stringEquals(Command,"quit"))
        {
            break;
        }
        else if(stringEquals(Command,"move"))
        {
            int to_f;
            cout<<"Enter the target Floor : ";
            cin>>to_f;
            cout<<"Enter the target room: ";
            int to_r;
            cin>>to_r;
            if (!cin)
           {
            break;
                
            }

            handleMoveCommand(to_f, to_r,
                       playerFloor, playerRoom,
                       energy, time,
                       horizontalConn,
                       inventory, inventoryCount,
                       emergencyTripsLeft,objectives[OBJ_LIFT2_ACTIVE]);

        }
        else if(stringEquals(Command,"inspect"))
        {
            handleInspectCommand(playerFloor, playerRoom,
                          energy, time,
                          roomEntities,
                          entityCounts[playerFloor-1][playerRoom-1],
                          objectives, score);

        }
        else if(stringEquals(Command,"collect"))
        { char symbol;
            cin>>symbol;
            bool picked=handleCollectCommand(symbol, playerFloor, playerRoom,
                          energy, time, score,
                          roomEntities,
                          entityCounts[playerFloor-1][playerRoom-1],
                          inventory,inventoryCount,
                          objectives);
                          if(picked&&symbol==ENT_EMERGENCY_CARD)
                          {
                            emergencyTripsLeft=3;
                            cout<<"The card grants 3 emergency trips on lift 2."<<endl;
                          }
        }
        else if(stringEquals(Command,"use"))
        { 
            char symbol;
            cin>>symbol;
            handleUseCommand(symbol, playerFloor, playerRoom,
                      energy, time, score,
                      inventory,inventoryCount,
                      objectives);
       }
       else if(stringEquals(Command,"unlock"))
       {
        char code[MAX_NAME_LEN];
        cin>>code;

        if(handleUnlockCabinetCommand(code,playerFloor,playerRoom,
                                objectives, score,roomEntities,
                                entityCounts[playerFloor-1][playerRoom-1]))
                                {
                                    applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
                                }
       }
       else if(stringEquals(Command,"save"))
       {
        if(saveGameStateToFile("out/savegame.txt",
                         playerFloor, playerRoom,
                         energy, time, score,
                         inventory,inventoryCount,
                         objectives,emergencyTripsLeft,
                         roomEntities,
                         entityCounts))
                         {
                            cout<<"GAME SAVED SUCCESSFULLY."<<endl;
                         }
                         else
                         {
                          cout<<"Not Able to save ."<<endl;
                         }
       }
       else if(stringEquals(Command,"load"))
       {
        if(loadGameStateFromFile("out/savegame.txt",
                         playerFloor, playerRoom,
                         energy, time, score,
                         inventory,inventoryCount,
                         objectives,emergencyTripsLeft,
                         roomEntities,
                         entityCounts))
                         {
                            cout<<"GAME LOADED SUCCESSFULLY."<<endl;
                         }
                         else
                         {
                          cout<<"Not Able to load ."<<endl;
                         }
       }
       else
       {
        cout<<"Unknown Command.."<<endl;

       }


       if(playerFloor==5 && playerRoom==2 && objectives[OBJ_PASSENGER_RESCUED]&&objectives[OBJ_TRAIN_KEY]&& objectives[OBJ_CAT_SECURED]&&!objectives[OBJ_TRAIN_PREPARED])
       {
        objectives[OBJ_TRAIN_PREPARED]=true;
        applyScoreDelta(score,SCORE_PREPARE_TRAIN);
        objectives[OBJ_MISSION_WON]=true;
        applyScoreDelta(score,SCORE_MISSION_VICTORY);
       }

    if(checkEndConditions(energy,time,objectives))  
    {
    if(!objectives[OBJ_MISSION_WON])
      {
    objectives[OBJ_MISSION_FAILED]=true;
      }
    writeGameSummaryReport("out/game_summary.txt",score,energy,time,objectives, objectives[OBJ_MISSION_WON]);
     break;
    }

               
    }           

    }

bool handleMoveCommand(int targetFloor, int targetRoom,
                       int& currentFloor, int& currentRoom,
                       int& energy, int& time,
                       const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                       const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                       int& emergencyTripsLeft, bool lift2Operational)
                       {

                        if(targetFloor==currentFloor&&targetRoom==currentRoom)
                        {
                            cout<<"You are already here "<<endl;
                            return false;
                        }
                        char connection_type;

                        if(!isDirectlyConnected(currentFloor, currentRoom, targetFloor, targetRoom,
                         horizontalConn,connection_type))
                         { 
                            cout<<"There is no direct path to that room"<<endl;
                            return false;
                         }

                         if(!canTraverse(targetFloor, targetRoom,connection_type,
                 inventory, inventoryCount,
                 emergencyTripsLeft, lift2Operational))
                 {
                if(connection_type=='L')
                {
                    cout<<":The door is locked , Master Key is needed."<<endl;
                }
                else if(connection_type=='#'||connection_type==' ')
                {
                    cout<<"The solid wall blocks your way."<<endl;
                }
                 else if(connection_type=='2')
                {
                    cout<<"Lift 2 needs the installed fuse and Lift pass or an emergency trips."<<endl;
                }
                 return false;
                 }
                 
                 int cost_energy =0;
                 int cost_time =0;
                 if(connection_type=='D'||connection_type=='L'||connection_type=='S')
                 {
                    cost_energy=COST_MOVE_ORDINARY_ENERGY;
                    cost_time=COST_MOVE_ORDINARY_TIME;
                 }
                 else if(connection_type=='W')
                 {
                    cost_energy=COST_MOVE_WINDOW_ENERGY;
                    cost_time=COST_MOVE_WINDOW_TIME;
                 }
                 else if(connection_type=='1'&& currentFloor==targetFloor)
                 {
                    cost_energy=COST_MOVE_ORDINARY_ENERGY;
                    cost_time=COST_MOVE_ORDINARY_TIME;
                 }
                else if(connection_type=='1'||connection_type=='2')
                  {
                   cost_energy=COST_MOVE_LIFT_ENERGY;
                   cost_time=COST_MOVE_LIFT_TIME;
                  }
                
                  
                bool normalLift = lift2Operational && hasItem(inventory,inventoryCount,ENT_LIFT_PASS);
                if(connection_type=='2' && !normalLift)
                {
                    emergencyTripsLeft=emergencyTripsLeft-1;
                }  

                applyResourceDelta(energy, time,cost_energy, cost_time);
                currentFloor=targetFloor;
                currentRoom=targetRoom;
                cout<<"You moved to Floor "<<currentFloor<<" Room "<<currentRoom<<endl;
                return true;


                       }

bool handleInspectCommand(int currentFloor, int currentRoom,
                          int& energy, int& time,
                          const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int entityCount,
                          bool objectives[NUM_OBJECTIVES], int& score)
                        
                       
      {
        char symbol;
        applyResourceDelta(energy,time,COST_INSPECT_ENERGY,COST_INSPECT_TIME);
        for(int i=0; i<entityCount;i++)
        {
            symbol=roomEntities[currentFloor-1][currentRoom-1][i];
        
        if(symbol==ENT_CLUE_4 && !objectives[OBJ_CLUE_4])
        {
            objectives[OBJ_CLUE_4]=true;
           applyScoreDelta(score, SCORE_CLUE_FOUND);
           cout<<"You found clue digit 4."<<endl;
        }
        if(symbol==ENT_CLUE_2 && !objectives[OBJ_CLUE_2])
        {
            objectives[OBJ_CLUE_2]=true;
           applyScoreDelta(score, SCORE_CLUE_FOUND);
           cout<<"You found clue digit 2."<<endl;
        }
          if(symbol==ENT_CLUE_7 && !objectives[OBJ_CLUE_7])
        {
            objectives[OBJ_CLUE_7]=true;
           applyScoreDelta(score, SCORE_CLUE_FOUND);
           cout<<"You found clue digit 7."<<endl;
        }

      }  
       return true;
    }            


bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
                          int& energy, int& time, int& score,
                          char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int& entityCount,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES])
                       
                          {
                            int pos=-1;
                        for(int i=0; i<entityCount; i++)
                        {
                       if(roomEntities[currentFloor-1][currentRoom-1][i]==itemSymbol)
                              {
                                pos=i;
                                 break;
                         }
                        }
                          if(pos==-1)
                           {
                            cout<<"The item is not here"<<endl;
                           return false;
                           }

                        
                       if(itemSymbol==ENT_PASSENGER ||itemSymbol==ENT_CAT ||itemSymbol==ENT_CONTROL_PANEL||
                         itemSymbol==ENT_CABINET_TRAIN_KEY||
                         itemSymbol==ENT_CLUE_2||
                        itemSymbol==ENT_CLUE_4||
                        itemSymbol==ENT_CLUE_7)
                              {
                               cout<<"You can not pick it up ."<<endl;
                               return false;
                        }
                           
                        

                        bool autoUse=(itemSymbol==ENT_ENERGY_PACK||itemSymbol==ENT_EMERGENCY_TOOLKIT||itemSymbol==ENT_OBSERVATION_TOKEN);
                        if(!autoUse && !addItem(inventory,inventoryCount, itemSymbol))
                        {
                            cout<<"The inventory has no space "<<endl;
                            return false;
                        }


    for(int j=pos; j<entityCount-1; j++)
    {
       roomEntities[currentFloor-1][currentRoom-1][j]=roomEntities[currentFloor-1][currentRoom-1][j+1];

         }
    roomEntities[currentFloor-1][currentRoom-1][entityCount-1]=ENT_NONE;
    entityCount--;

    applyResourceDelta(energy,  time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);
                      

    if(itemSymbol==ENT_MASTER_KEY && !objectives[OBJ_MASTER_KEY])
        {
            objectives[OBJ_MASTER_KEY]=true;
           applyScoreDelta(score, SCORE_KEY_COLLECT);
           cout<<"You found Master Key."<<endl;
        }
         if(itemSymbol==ENT_ENERGY_PACK)
                        {

                            applyResourceDelta(energy,time,BONUS_ENERGY_PACK,0);
                            cout<<"You have used the energy pack."<<endl;
                            return true;

                        }
                        else if(itemSymbol==ENT_EMERGENCY_TOOLKIT)
                        {
                            applyResourceDelta(energy,time,BONUS_EMERGENCY_TOOLKIT,0);
                            cout<<"You have used Emergency toolkit ."<<endl;
                            return true;
                            
                        }
                        else if(itemSymbol==ENT_OBSERVATION_TOKEN)
                        {
                             applyResourceDelta(energy,time,0,BONUS_OBSERVATION_TOKEN);
                            cout<<"You have used Observation Token ."<<endl;
                            return true;
                            
                        }
            if(itemSymbol==ENT_LIFT_PASS && !objectives[OBJ_LIFT_PASS])
        {
            objectives[OBJ_LIFT_PASS]=true;
           applyScoreDelta(score, SCORE_LIFT_PASS);
           cout<<"Now you have the lift pass."<<endl;
        }
          if(itemSymbol==ENT_FUSE && !objectives[OBJ_FUSE_COLLECTED])
        {
            objectives[OBJ_FUSE_COLLECTED]=true;
           cout<<"Now have the FUSE."<<endl;
        }
          if(itemSymbol==ENT_CAT_CARRIER && !objectives[OBJ_CAT_CARRIER])
        {
            objectives[OBJ_CAT_CARRIER]=true;
          
           cout<<"Now you have the cat carrier."<<endl;
        }
        
    return true;
        }     
                       

bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES])
                      {
                        if(!hasItem(inventory,inventoryCount,itemSymbol))
                        {
                            cout<<"You don't have this item ."<<endl;
                            return false;
                        }
                        if(itemSymbol==ENT_MEDICAL_KIT)
                        {
                            if(currentFloor==4 && currentRoom==1)
                            {
                            applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
                            removeItem(inventory,inventoryCount,itemSymbol);
                            cout<<"You have used Medical Kit."<<endl;
                            applyScoreDelta(score,SCORE_RESCUE_PASSENGER);
                            objectives[OBJ_PASSENGER_RESCUED]=true;
                            return true;
                            }
                            else
                            {
                                cout<<"Medical kit cannot use here"<<endl;
                                return false;
                            }
                        }
                        else if(itemSymbol==ENT_CAT_CARRIER)
                        {
                            if(currentFloor==3 && currentRoom==3)
                            {
                            applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
                            removeItem(inventory,inventoryCount,itemSymbol);
                            cout<<"You have used Cat Carrier."<<endl;
                            applyScoreDelta(score,SCORE_SECURE_CAT);
                            objectives[OBJ_CAT_SECURED]=true;
                            return true;
                            }
                            else
                            {
                                cout<<"CAT carrier cannot use here."<<endl;
                                return false;
                            }
                            
                        }
                        else if(itemSymbol==ENT_FUSE)
                        {
                         if(currentFloor==3 && currentRoom==4)
                            {
                                if(installFuseControlPanel(inventory,inventoryCount,
                                objectives, score))
                                 {
                                    applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
                                    cout<<"You Installed the Fuse."<<endl;
                                  return true;
                                  }
                               cout<<"You cannot install fuse."<<endl;
                              return false;
                            }
                            else{
                                cout<<"The Fuse can be use in Room 4, Floor 3"<<endl;
                                return false;
                            }
                
                        }
                        
                        cout<<"You cannot use that."<<endl;
                        return false;
                        

                       }

bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
                                bool objectives[NUM_OBJECTIVES], int& score,
                                char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                                int& entityCount)
        {
            (void)roomEntities;
            (void)entityCount;
        if(currentFloor!=5 || currentRoom!=1)  
        {
            cout<<"There is no cabinet here ."<<endl;
            return false;
        } 
        else
        {
            if(objectives[OBJ_CABINET_UNLOCKED])
            {
                cout<<"The Cabinet is already open ."<<endl;
                return false;
            }
            else if(verifyCabinetCode(code,objectives)==false)
            {
                cout<<"Wrong code , or you have not entered correct clue number ."<<endl;
                return false;
            }
            else
            {
                objectives[OBJ_CABINET_UNLOCKED]=true;
                applyScoreDelta(score,SCORE_CABINET_UNLOCK);
                objectives[OBJ_TRAIN_KEY]=true;
                applyScoreDelta(score,SCORE_TRAIN_KEY);
                cout<<"The cabinet opens. You take the train key."<<endl;
                return true;
            }
        } 
       
        }

bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES])
{
    if(objectives[OBJ_MISSION_WON])
    {
        cout<<"Mission Complete..."<<endl;
        return true;
    }
    else if(energy<=0||time<=0)
        {
            cout<<"Game Over.."<<endl;
            return true;
        }
        else{
            return false;
        }

                       }

// Modular simulation loop using primitive variables
