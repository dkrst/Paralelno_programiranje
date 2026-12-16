#include <stdio.h>
#include <mpi.h>
#include <string.h>

#define ROOT_ID 0

#define TAG0 100
#define TAG1 200
#define TAG3 300

int main(int argc, char **argv) {
  int myId, nProc;
  int nlen, k;
  char root_name[200], pname[200], msg1[450];

  MPI_Init(&argc, &argv);
  MPI_Comm_size(MPI_COMM_WORLD, &nProc);
  MPI_Comm_rank(MPI_COMM_WORLD, &myId);

  MPI_Get_processor_name(pname, &nlen);

  if (myId == ROOT_ID) { 
    // Posalji svoje ime svima u petlji
    for (k=1; k<nProc; k++)
      MPI_Send(pname, nlen+1, MPI_CHAR, k, TAG0+k, MPI_COMM_WORLD);

    // Primi povratnu poruku od svih u petlji

    printf("ROOT: %s\n", pname);
    printf("----------------------------\n");
    for (k=1; k<nProc; k++) {
      MPI_Recv(msg1, 450, MPI_CHAR, k, TAG1+k, MPI_COMM_WORLD, NULL); 
      printf("[%d]: %s\n", k, msg1);
    }
  } else {
    // Primi poruku od ROOT_ID
    MPI_Recv(root_name, 200, MPI_CHAR, ROOT_ID, TAG0+myId, \
	     MPI_COMM_WORLD, NULL);
    // Slozi povratnu poruku i posalji je ROOT_ID
    sprintf(msg1, "my name:%s \t ROOT: %s", pname, root_name); 
    MPI_Send(msg1, strlen(msg1)+1, MPI_CHAR, ROOT_ID, TAG1+myId, \
	     MPI_COMM_WORLD);
  }

  MPI_Finalize();
  return 0;
}

