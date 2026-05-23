#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <string.h>
#include <sys/wait.h>

#define MAXIMO_CANCIONES 10

char **playlist = NULL;
int total_canciones = 0;

pid_t reproductor_pid = 0;
int pausado = 0;

	void listar_canciones(char *ruta){
			DIR *d;
			struct dirent *dir;
			d = opendir(ruta);
			if (d == NULL) {
				printf("error no podes abrir esto\n");
				return;
			
    }
       printf("--lista de canciones ---\n");
    while ((dir = readdir(d)) != NULL) {
		if(dir->d_name[0] == '.') {
			continue;
		}
		if (strstr(dir->d_name, ".mp3") != NULL) {
		    size_t len = strlen(ruta) + strlen(dir->d_name) +2;
		    char* full_path = malloc(len);
		    if (!full_path) continue;
		    snprintf(full_path, len, "%s/%s", ruta, dir->d_name);
		    printf("encontrado: %s\n", full_path);
		    
		    total_canciones++;
		    playlist = realloc(playlist, total_canciones * sizeof(char *));
			if (playlist == NULL) {
				perror("ERROR de realloc");
				exit(1);

			}
				playlist[total_canciones - 1] = full_path;
		}
	}	
    
    closedir(d);
}	
	void reproducir_cancion(char *ruta) {		 
		reproductor_pid = fork();
		if (reproductor_pid == 0) {
			setsid();
			execlp("mpg123", "mpg123", "-q", ruta, NULL);
			perror("error al ejecutar mpg123");
			exit(1);
		}	
	}		
void toogle_pausa() {
	if(reproductor_pid > 0) {
		if(!pausado) {
			kill(reproductor_pid, SIGSTOP);
			printf("paren todo cabrones\n");
			pausado = 1;
			
		} else {
			
			kill(reproductor_pid, SIGCONT);
			printf("reproducionndo\n");
			pausado = 0;
        }	
     }		
   }
   void detener_cancion() {
    if (reproductor_pid > 0) {
        kill(reproductor_pid, SIGKILL);
        waitpid(reproductor_pid, NULL, 0); 
        reproductor_pid = -1; 
    }
}
     
int main() {
	signal(SIGCHLD, SIG_IGN);  // No quiero zombies
    char *ruta = "/CAMBIAR_RUTA";  // <-- CAMBIAR ESTO a tu carpeta de musica
    listar_canciones(ruta);

    if (total_canciones == 0) {
        printf("No hay .mp3, comprate un disco\n");
        return 1;
    }

    int actual = -1;  // -1 = nada sonando
    int opcion;

    while (1) {
        printf("\n=== REPRODUCTOR HACKER ===\n");
        printf("1. Mostrar playlist\n");
        printf("2. Elegir cancion\n");
        printf("3. Pausa / Play\n");
        printf("4. Salir\n");
        printf("> ");
        scanf("%d", &opcion);

        if (opcion == 1) {
			if(total_canciones == 0){
		   printf("no hay canciones\n");
	   } else {
		   printf("ostia hay canciones\n");
		   for(int i = 0; i < total_canciones; i++){
		   if(i == actual) {
			   printf("> %d. %s\n", i + 1, playlist[i]);
            } else {
                printf("  %d. %s\n", i + 1, playlist[i]);
            }
        }
        printf("----------------\n");
    }
}

        else if (opcion == 2) {
            if(total_canciones == 0) {
				printf("no hay canciones chaval\n");
			} else {
				int eleccion;
				if(total_canciones > 0) {
					printf("elije una cancion (1 al %d): ", total_canciones );
					if (scanf("%d", &eleccion) == 1 && eleccion >= 1 && eleccion <= total_canciones) {
						actual = eleccion - 1;
						reproducir_cancion(playlist[actual]);
						printf("reproduciendo: %s\n", playlist[actual]);
					} else {
						printf("opcion valida\n");
						while (getchar() != '\n'){}
						}
					}
				}
        }
        else if (opcion == 3) {
    if (reproductor_pid <= 0) {
        printf("No hay ninguna canción sonando.\n");
    } else {
        toogle_pausa();
    }
}   
        else if (opcion == 4) {
			detener_cancion();
            printf("hasta la proxima pero seguro sera nunca\n");
              for (int i = 0; i < total_canciones; i++) {
    free(playlist[i]);
}
free(playlist); 
            break;
               
       } else {
            printf("Opcion invalida\n");
            return 0;
        }
    }
    
}
	

