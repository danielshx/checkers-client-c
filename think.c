#include "think.h"
#include "common.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <math.h>
#include <time.h>
#include <stdlib.h>

int queenmove(char color, int row, int col, int direction, struct SharedData *shared_data){
   int upL = 1,downL = 1, upR = 1 ,downR = 1, count = 1;

   if(color == 'w'){
   //upL
   while(count<7){
     
      if(row<count || col < count || direction == 1){
         upL=upL-1;
         break;
      }

      
      if(upL>0){
      if(shared_data->gameBoard[row-count][col-count] == 'w' || shared_data->gameBoard[row-count][col-count] == 'W'){
         upL = upL-1;
         break;
      } else
      if(shared_data->gameBoard[row-count][col-count] == 'b' || shared_data->gameBoard[row-count][col-count] == 'B'){
         if((row-count-1) >= 0 && (col-count-1) >= 0){
           if(shared_data->gameBoard[row-count-1][col-count-1] == '*'){
            
            upL=upL+11;
            int move2 = queenmove('w',row-count-1,col-count-1,4, shared_data);
           
            if(move2>10 && (move2<50 ||move2>100)){
              
               upL=upL + move2*100;
               
            }
            break;
           } else {
            upL = upL-1;
            break;
           }
         } else{
         upL = upL-1;
      break;}
      } 
   }

   upL++;
   count++;   
   }
   count=1;

      //upR
   while(count<7){
      
      if(row<count || col > 7-count || direction == 2){
         upR=upR-1;
         break;
      }

      
      if(upR>0){
      if(shared_data->gameBoard[row-count][col+count] == 'w' || shared_data->gameBoard[row-count][col+count] == 'W'){
         upR = upR-1;
         break;
      } else
      if(shared_data->gameBoard[row-count][col+count] == 'b' || shared_data->gameBoard[row-count][col+count] == 'B'){
         if((row-count-1) >= 0 && (col+count+1) <= 7){
           if(shared_data->gameBoard[row-count-1][col+count+1] == '*'){
            upR=upR+21;
            int move2 = queenmove('w',row-count-1,col+count+1,3, shared_data);
            if(move2>10 && (move2<50 ||move2>100)){
               
               upR=upR + move2*100;
            }
            break;
           } else {
            upR = upR-1;
            break;
           }
         } else{
         upR = upR-1;
      break;}
      } 
   }

   upR++;
   count++;   
   }
   count=1;

      //downL
   while(count<7){
     
      if(row> 7 - count || col < count || direction ==3){
         downL=downL-1;
         break;
      }

      
      if(downL>0){
      if(shared_data->gameBoard[row+count][col-count] == 'w' || shared_data->gameBoard[row+count][col-count] == 'W'){
         downL = downL-1;
         break;
      } else
      if(shared_data->gameBoard[row+count][col-count] == 'b' || shared_data->gameBoard[row+count][col-count] == 'B'){
         if((row+count+1) <= 7 && (col-count-1) >= 0){
           if(shared_data->gameBoard[row+count+1][col-count-1] == '*'){
            downL=downL+31;
            int move2 = queenmove('w',row+count+1,col-count-1,2, shared_data);
            if(move2>10 && (move2<50 ||move2>100)){
               downL=downL + move2*100;
            }
            break;
           } else {
            downL = downL-1;
            break;
           }
         } else{
         downL = downL-1;
      break;}
      } 
   }

   downL++;
   count++;   
   }
   count=1;

      //downR
   while(count<7){
      
      if(row> 7-count || col > 7-count || direction == 4){
         downR=downR-1;
         break;
      }

      
      if(downR>0){
      if(shared_data->gameBoard[row+count][col+count] == 'w' || shared_data->gameBoard[row+count][col+count] == 'W'){
         downR = downR-1;
         break;
      } else
      if(shared_data->gameBoard[row+count][col+count] == 'b' || shared_data->gameBoard[row+count][col+count] == 'B'){
         if((row+count+1) <= 7 && (col+count+1) <= 7){
           if(shared_data->gameBoard[row+count+1][col+count+1] == '*'){
            downR=downR+41;
            int move2 = queenmove('w',row+count+1,col+count+1,1, shared_data);
            if(move2>10 && (move2<50 ||move2>100)){
               downR=downR + move2*100;
            }
            break;
           } else {
            downR = downR-1;
            break;
           }
         } else{
         downR = downR-1;
      break;}
      } 
   
   }
    downR++;
   count++;   
   }  
   }

   if(color == 'b'){ 
   //upL
   while(count<7){
      if(row<count || col < count || direction == 1){
         upL=upL-1;
         break;
      }

      
      if(upL>0){
      if(shared_data->gameBoard[row-count][col-count] == 'b' || shared_data->gameBoard[row-count][col-count] == 'B'){
         upL = upL-1;
         break;
      } else
      if(shared_data->gameBoard[row-count][col-count] == 'w' || shared_data->gameBoard[row-count][col-count] == 'W'){
         if((row-count-1) >= 0 && (col-count-1) >= 0){
           if(shared_data->gameBoard[row-count-1][col-count-1] == '*'){
            upL=upL+11;
            int move2 = queenmove('b',row-count-1,col-count-1,4, shared_data);
            if(move2>10 && (move2<50 ||move2>100)){
               upL=upL + move2*100;
            }
            break;
           } else {
            upL = upL-1;
            break;
           }
         } else{
         upL = upL-1;
      break;}
      } 
   }

   upL++;
   count++;   
   }
   count=1;

      //upR
   while(count<7){
      if(row<count || col > 7-count || direction == 2){
         upR=upR-1;
         break;
      }

      
      if(upR>0){
      if(shared_data->gameBoard[row-count][col+count] == 'b' || shared_data->gameBoard[row-count][col+count] == 'B'){
         upR = upR-1;
         break;
      } else
      if(shared_data->gameBoard[row-count][col+count] == 'w' || shared_data->gameBoard[row-count][col+count] == 'W'){
         if((row-count-1) >= 0 && (col+count+1) <= 7){
           if(shared_data->gameBoard[row-count-1][col+count+1] == '*'){
            upR=upR+21;
            int move2 = queenmove('b',row-count-1,col+count+1,3, shared_data);
            if(move2>10 && (move2<50 ||move2>100)){
               upR=upR + move2*100;
            }
            break;
           } else {
            upR = upR-1;
            break;
           }
         } else{
         upR = upR-1;
      break;}
      } 
   }

   upR++;
   count++;   
   }
   count=1;

      //downL
   while(count<7){
      if(row> 7 - count || col < count || direction == 3){
         downL=downL-1;
         break;
      }

      
      if(downL>0){
      if(shared_data->gameBoard[row+count][col-count] == 'b' || shared_data->gameBoard[row+count][col-count] == 'B'){
         downL = downL-1;
         break;
      } else
      if(shared_data->gameBoard[row+count][col-count] == 'w' || shared_data->gameBoard[row+count][col-count] == 'W'){
         if((row+count+1) <= 7 && col-count-1 >= 0){
           if(shared_data->gameBoard[row+count+1][col-count-1] == '*'){
            downL=downL+31;
            int move2 = queenmove('b',row+count+1,col-count-1,2, shared_data);
            if(move2>10 && (move2<50 ||move2>100)){
               downL=downL + move2*100;
            }
            break;
           } else {
            downL = downL-1;
            break;
           }
         } else{
         downL = downL-1;
      break;}
      } 
   }

   downL++;
   count++;   
   }
   count=1;

      //downR
   while(count<7){
      if(row> 7-count || col > 7-count || direction == 4){
         downR=downR-1;
         break;
      }

      
      if(downR>0){
      if(shared_data->gameBoard[row+count][col+count] == 'b' || shared_data->gameBoard[row+count][col+count] == 'B'){
         downR = downR-1;
         break;
      } else
      if(shared_data->gameBoard[row+count][col+count] == 'w' || shared_data->gameBoard[row+count][col+count] == 'W'){
         if((row+count+1) <= 7 && (col+count+1) <= 7){
           if(shared_data->gameBoard[row+count+1][col+count+1] == '*'){
            downR=downR+41;
            int move2 = queenmove('b',row+count+1,col+count+1,1, shared_data);
            if(move2>10 && (move2<50 ||move2>100)){
               downR=downR + move2*100;
            }
            break;
           } else {
            downR = downR-1;
            break;
           }
         } else{
         downR = downR-1;
      break;}
      } 
   
   }
    downR++;
   count++;   
   }  
   } 

   if(upR>10 && downL >10){
      if(upR>downL){
         
         if(upR>100){
            if(upR/100%10==20){
            upR = upR+ downL*10000;downL=downL+upR%1000/100+upR%10;}}
         else {upR = upR+ downL*100;downL=downL+upR%1000/100+upR%10;}
      }else {  
         
         if(downL>100){
            if(downL/100%10==30){
            downL = downL+ upR*10000;upR=upR+downL%1000/100+downL%10;}}
         else {downL = downL+ upR*100;upR=upR+downL%1000/100+downL%10;}
         }
   }
   if(upL>10 && downR >10){
      if(upL>downR){
         
         if(upL>100){
            if(upL/100%10 == 10){
            upL = upL+ downR*10000;downR=downR+upL%1000/100+upL%10;}}
         else {upL = upL+ downR*100;downR=downR+upL%1000/100+upL%10;}
      }else {  
         
         if(downR>100){
            if(downR/100%10 == 40){
            downR = downR+ upL*10000;upL=upL+downR%1000/100+downR%10;}}
         else {downR = downR+ upL*100;upL=upL+downR%1000/100+downR%10;}
         }
   }
  
   int max = upL;
   
   if(max<upR){
      max = upR;
      
   } 
   if(max<downL){
      max = downL;
   } 
   if(max<downR){
      max = downR;
   } 
   if(max>0){
      if(max<10){
         if(max == upL){max=max+50;}
         else if(max == upR ){max=max+60;}
         else if(max == downL ){max=max+70;}
         else if(max == downR ){max=max+80;}
      }
      
      return max;
   }
      
   return 0;

}

long convertQueenZug(int res, int row, int col){
   int count=100, stepCount=1, direction=0;
   long solution= col*10+ (8-row);
   while(res>0){

      if(res>50 && res <100){
      direction = (res /10) -4;   
      res=0;
      }else 
      if(res>10){
         stepCount = res %10; 
         res = res /10;
         direction = res %10;   
         res = res /10;      
      } 

     if(direction == 1){
     row=row-stepCount;
     col=col-stepCount;
     } else
     if(direction == 2){
     row=row-stepCount;
     col=col+stepCount;
     } else 
     if(direction == 3){
     row=row+stepCount;
     col=col-stepCount;
     } else
     if(direction == 4){
     row=row+stepCount;
     col=col+stepCount;
     } 
     
     solution = (10*col+(8-row))  *count + solution;
     count=count*100;
     
   }

   return solution;
}

int findmove(char color, int row, int col, struct SharedData *shared_data){
   int upL = 0,downL = 0, upR = 0 ,downR = 0;

   if(row < 1){
      upL = -1;
      upR = -1;
   }
   if(row > 6){
      downL = -1;
      downR = -1;
   }
   if(col <1){
      upL = -1;
      downL = -1;
   }
   if(col > 6){
      upR = -1;
      downR = -1;
   }
   

   if(upL != -1 && color == 'w'){
      if(shared_data->gameBoard[row-1][col-1] == '*'){
         upL = 1;
      } else if(shared_data->gameBoard[row-1][col-1] == 'b' || shared_data->gameBoard[row-1][col-1] == 'B'){
         if(row > 1 && col > 1) {
            if(shared_data->gameBoard[row-2][col-2] == '*'){
               upL = 5;
               int move2 = findmove(color, row-2, col-2, shared_data);
               if(move2 < 5 ||move2 > 10){
                  return move2*10+1;
               }
               return 1;
            }
         }
      } else {
         upL = -1;
      }
   }
  

   if(upR != -1 && color == 'w'){
      if(shared_data->gameBoard[row-1][col+1] == '*'){
         upR = 1;
      } else if(shared_data->gameBoard[row-1][col+1] == 'b' || shared_data->gameBoard[row-1][col+1] == 'B'){
         if(row > 1 && col < 6) {
            if(shared_data->gameBoard[row-2][col+2] == '*'){
               upR = 5;
               int move2 = findmove(color, row-2, col+2, shared_data);
               if(move2 < 5 ||move2 > 10){
                  return move2*10+2;
               }
               return 2;
            }
         }
      } else {
         upR = -1;
      }
   }

   if(downL != -1 && color == 'b'){
      if(shared_data->gameBoard[row+1][col-1] == '*'){
         downL = 1;
      } else if(shared_data->gameBoard[row+1][col-1] == 'w' || shared_data->gameBoard[row+1][col-1] == 'W'){
         if(row < 6 && col > 1) {
            if(shared_data->gameBoard[row+2][col-2] == '*'){
               downL = 5;
               int move2 = findmove(color, row+2, col-2, shared_data);
               if(move2 < 5 ||move2 > 10){
                  return move2*10+3;
               }
               return 3;
            }
         }
      } else {
         downL = -1;
      }
   }

   if(downR != -1 && color == 'b'){
      if(shared_data->gameBoard[row+1][col+1] == '*'){
         downR = 1;
      } else if(shared_data->gameBoard[row+1][col+1] == 'w' || shared_data->gameBoard[row+1][col+1] == 'W'){
         if(row < 6 && col < 6) {
            if(shared_data->gameBoard[row+2][col+2] == '*'){
               downR = 5;
               int move2 = findmove(color, row+2, col+2, shared_data);
               if(move2 < 5 ||move2 > 10){
                  return move2*10+4;
               }
               return 4;
            }
         }
      } else {
         downR = -1;
      }
   }

   srand(time(NULL));
   int x = rand() % 2;
   if(upL == 1 && upR == 1 && x){
      return 6;
   }
 
   if (upL == 1) return 5;
   if (upR == 1) return 6;
   if(downL == 1 && downR == 1 && x){
      return 8;
   }
   if (downL == 1) return 7;
   if (downR == 1) return 8;

return 9;
}

int convertZug(int way, int row, int col){
   int a = 8-row, b = col, c ,d, extra = way, e =0;
    if(way>10) {
       way = way%10;  
      }
   
      if(way<5){
      if(way<3){
         if(way==1) {
            c=a+2;
            d=b-2;
         } else{
            c=a+2;
            d=b+2;
         }
      } else if(way==3){
            c=a-2;
            d=b-2;
      } else {
            c=a-2;
            d=b+2;
      }
   } else if(way<7){
         if(way==5) {
            c=a+1;
            d=b-1;
         } else{
            c=a+1;
            d=b+1;
         }
      } else if(way==7){
            c=a-1;
            d=b-1;
      } else {
            c=a-1;
            d=b+1;
      }
       
      if(extra >10){
      extra = extra/10;  
      extra =convertZug(extra,8-c,d);
      e = extra / 100;
      }

      return ((d*1000+c*100+b*10+a)+ e*10000);
}

long schleifeZugFinden(char color, struct SharedData *shared_data, int round){
   int j =0, col = 10, row = 10, way = 10, counter  = 0, flag = 0;
   long res = 10;
   srand(time(NULL));
   int x = rand() % 6;
   
   for(int i = 0; i < 8;i++){
      if(i%2 == 0){j = 1;}else {j=0;}

      while(j <8){
        
        if(color == shared_data->gameBoard[i][j]){
        res = findmove(color,i,j, shared_data);
        
        if(res != 9){
            row = i;
            col = j;
            way = res;
            flag = 0;
         }
         if(res<5 || res > 10) {
            return convertZug(way, row, col);
         }
         
         counter++;
      } else if((color == 'w' && shared_data->gameBoard[i][j] == 'W') || (color == 'b' && shared_data->gameBoard[i][j] == 'B')){
         res = queenmove(color,i,j,0, shared_data);
        if(res != 0){
            row = i;
            col = j;
            flag = 1;
         }
         if((res> 10 && res < 50) || res > 100) {
            return convertQueenZug(res, row, col);
         }
         counter++;
      } 
      if(row<10 && round == 2){
       x++;
         if(x >3 && flag== 0){
            return convertZug(way, row, col);
         } else if(x>3 && flag ==1) {
            return convertQueenZug(res, row, col);
         }
      }
      j=j+2;
      } 
      if(counter == 12) {
         break;
        }
   }

   if(round==2){
   if(way < 10 && flag == 0) {
      return convertZug(way, row, col);
   }
   if(flag){
      return convertQueenZug(res, row, col);
   }
   } else {
   return schleifeZugFinden(color, shared_data,2);
   }

   return 0;
}

// think()-Methode: Spielstand aus SHM lesen und in ASCII ausgeben
void think(struct SharedData *shared_data, int pipe_write_fd) {
    if (shared_data == NULL) {
        printf("FEHLER: Kein Zugriff auf Shared Memory!\n");
        return;
    }
    
    printf("\n=== THINK() - SPIELSTAND AUSGABE ===\n");
    printf("Game Name: %s\n", shared_data->gameName);
    printf("Own Player Number: %d\n", shared_data->ownPlayerNumber);
    printf("Number of Players: %d\n", shared_data->numberOfPlayers);
    printf("Thinker PID: %d\n", shared_data->thinkerPID);
    printf("Connector PID: %d\n", shared_data->connectorPID);
    
    printf("\nPlayer List:\n");
    for (int i = 0; i < shared_data->numberOfPlayers; i++) {
        printf("  Player %d: %s (Ready: %s)\n", 
               shared_data->playerList[i].number,
               shared_data->playerList[i].name,
               shared_data->playerList[i].isReady ? "JA" : "NEIN");
    }
    
    // Einfaches ASCII-Spielfeld ausgeben (aktuell leer, wird spÃ¤ter mit echten Daten gefÃ¼llt)
    printf("\nSpielfeld (ASCII):\n");
    printf("    A B C D E F G H\n");
    printf("  +-----------------+\n");
    for (int row = 0; row < 8; row++) {
        printf("%d |",8 - row);
        for (int col = 0; col < 8; col++) {
            char piece = shared_data->gameBoard[row][col];
            if (piece == '\0') piece = '.';  // Leeres Feld
            printf(" %c", piece);
        }
        printf(" |%d\n",8- row);
    }
    printf("  +-----------------+\n");
    printf("    A B C D E F G H\n");
    
    // Fiktiven Spielzug erstellen (wie in der Aufgabe gefordert)
    const char *move;
    long zug = 0;
    
    if (shared_data-> ownPlayerNumber == 0) {
        move = "A3:B4";  // Heller Spieler
        zug = schleifeZugFinden('w', shared_data,1);
    } else {
        move = "B6:A5";  // Dunkler Spieler
        zug = schleifeZugFinden('b', shared_data,1);
    }

    int temp5;
    char str1[20] = ""; 
    char str2[] = "00:";
    
    while(zug>99){
      temp5 = zug%100;
      str2[0] = 'A' + (temp5/10);
      str2[1] = (temp5%10) + '0';
      strcat(str1,str2);
      zug = zug/100;
    }
    temp5 = zug%100;
      str2[0] = 'A' + (temp5/10);
      str2[1] = (temp5%10) + '0';
      str2[2] = '\0';
      strcat(str1,str2);
      move = str1;
    
    printf("Berechneter Spielzug: %s\n", move);
    printf("=== ENDE THINK() ===\n");
    
    // Spielzug in die Pipe schreiben (fÃ¼r Meilenstein 3)
    if (pipe_write_fd != -1) {
        char move_buf[64];
        snprintf(move_buf, sizeof(move_buf), "%s\n", move);
        write(pipe_write_fd, move_buf, strlen(move_buf));
    }
}