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

  if (myId == ROOT_ID) {
    // Broadcast poruke
    MPI_Get_processor_name(root_name, &nlen); 
    MPI_Bcast(root_name, 200, MPI_CHAR, ROOT_ID, MPI_COMM_WORLD);
	
    // Primi povratnu poruku od svih u petlji
    printf("ROOT: %s\n", root_name);
    printf("----------------------------\n");
    for (k=1; k<nProc; k++) {
      MPI_Recv(msg1, 450, MPI_CHAR, k, TAG1+k, MPI_COMM_WORLD, NULL); 
      printf("[%d]: %s\n", k, msg1);
    }
  } else {
    MPI_Get_processor_name(pname, &nlen);

    MPI_Bcast(root_name, 200, MPI_CHAR, ROOT_ID, MPI_COMM_WORLD);
    // Slozi povratnu poruku i posalji na ROOT_ID
    sprintf(msg1, "my name:%s \t ROOT: %s", pname, root_name); 
    MPI_Send(msg1, strlen(msg1)+1, MPI_CHAR, ROOT_ID, TAG1+myId, \
	     MPI_COMM_WORLD);
  }

  MPI_Finalize();
  return 0;
}

