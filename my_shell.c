#include  <stdio.h>
#include  <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

#define MAX_INPUT_SIZE 1024
#define MAX_TOKEN_SIZE 64
#define MAX_NUM_TOKENS 64

/* Splits the string by space and returns the array of tokens
*
*/
char **tokenize(char *line)
{
  char **tokens = (char **)malloc(MAX_NUM_TOKENS * sizeof(char *));
  char *token = (char *)malloc(MAX_TOKEN_SIZE * sizeof(char));
  int i, tokenIndex = 0, tokenNo = 0;

  for(i =0; i < strlen(line); i++){

    char readChar = line[i];

    if (readChar == ' ' || readChar == '\n' || readChar == '\t'){
      token[tokenIndex] = '\0';
      if (tokenIndex != 0){
	tokens[tokenNo] = (char*)malloc(MAX_TOKEN_SIZE*sizeof(char));
	strcpy(tokens[tokenNo++], token);
	tokenIndex = 0; 
      }
    } else {
      token[tokenIndex++] = readChar;
    }
  }
 
  free(token);
  tokens[tokenNo] = NULL ;
  return tokens;
}

int fore =-1;
void handler(int sig){
	if(fore > 0){
		kill(fore,SIGINT);
		fore =-1;
	}
}

int main(int argc, char* argv[]) {
	char  line[MAX_INPUT_SIZE];            
	char  **tokens;              
	int i;
	int curr =0;
	pid_t back[64];

	while(1) {			
		/* BEGIN: TAKING INPUT */
		bzero(line, sizeof(line));
		printf("$ ");
		scanf("%[^\n]", line);
		getchar();

		// printf("Command entered: %s (remove this debug output later)\n", line);
		/* END: TAKING INPUT */

		line[strlen(line)] = '\n'; //terminate with new line
		tokens = tokenize(line);
   
       //do whatever you want with the commands, here we just print them
	   	//while(waitpid(-1,&status,WNOHANG)>0){printf("Shell: Background process finished \n");}
        //signal(SIGINT,handle);
        if(tokens==NULL || tokens[0]== NULL){continue;}

		if(strcmp(tokens[0],"exit")==0){
			for (int i=0 ; i<curr ; i++){
				kill(back[i],9);
			}
            for(i=0;tokens[i]!=NULL;i++){
			free(tokens[i]);
		    }
		    free(tokens);
			return(0) ;
		}

		for (int i = 0; i < 64; i++){
			int w = waitpid(-1,NULL,WNOHANG);
			if (w > 0){
				int p=64;
				for(int j=0;j<curr;j++){
					if(back[j]==w){p=j;}
					if(j>=p)back[j]=back[j+1];
				}
				curr--;
				printf("Shell: Background process finished \n");
			}
		}

	    int j=-1;
	    for(i=0;tokens[i]!=NULL;i++){if(strcmp(tokens[i],"&")==0){j=i;tokens[j]=NULL;}}
		
		if(strcmp(tokens[0],"cd")==0){
						if(chdir(tokens[1])<0){
                			printf("Shell: Incorrect command\n");
						}
		}
		else{
	    int ret = fork();
		if(ret<0){printf("error");}
	    if(ret == 0){
					setpgid(0,0);
					if(execvp(tokens[0],tokens)==-1){
						printf("Shell:Incorrect command \n");
                        waitpid(ret,NULL,0);
					}
	   				exit(0);}//return 0
		else {if(j==-1 ){//pid_t x = waitpid(ret,NULL,0);
						signal(SIGINT, handler);
						fore = ret;
						int w = waitpid(ret,NULL,0);
						fore = -1;}//
		else {back[curr]=ret;curr++;}
		}}
		
		// for(i=0;tokens[i]!=NULL;i++){
		// 	printf("found token %s (remove this debug output later)\n", tokens[i]);
		// }
       
		// Freeing the allocated memory	
		for(i=0;tokens[i]!=NULL;i++){
			free(tokens[i]);
		}
		free(tokens);
		usleep(100000);

	}
	return 0;
}
