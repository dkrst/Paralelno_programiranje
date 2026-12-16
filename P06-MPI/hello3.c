#include <stdio.h>
#include <mpi.h>
#include <string.h>
#include <stdlib.h>

#define ROOT_ID 0

int main(int argc, char **argv) {
  int myId, nProc;
  int nlen, k;
  char root_name[200], pname[200], msg1[450];
  char *msg2=NULL;

  MPI_Init(&argc, &argv);
  MPI_Comm_size(MPI_COMM_WORLD, &nProc);
  MPI_Comm_rank(MPI_COMM_WORLD, &myId);

  if (myId == ROOT_ID) {
    MPI_Get_processor_name(root_name, &nlen); 
    MPI_Bcast(root_name, 200, MPI_CHAR, ROOT_ID, MPI_COMM_WORLD);
	
    // Memorija za sve poruke samo u ROOT_ID
    msg2 = (char*)malloc(nProc*450*sizeof(MPI_CHAR));
    // Gather poruka svih procesa
    MPI_Gather(msg1, 450, MPI_CHAR, msg2, \
	       450, MPI_CHAR, ROOT_ID, MPI_COMM_WORLD);
 
    printf("ROOT: %s\n", root_name);
    printf("----------------------------\n");
    for (k=1; k<nProc; k++)
      printf("[%d]: %s\n", k, &msg2[k*450]);

  } else {
    MPI_Get_processor_name(pname, &nlen);
    MPI_Bcast(root_name, 200, MPI_CHAR, ROOT_ID, MPI_COMM_WORLD);

    // Slozi povratnu poruku i vrati je rootu
    sprintf(msg1, "my name:%s \t ROOT: %s", pname, root_name); 
    MPI_Gather(msg1, 450, MPI_CHAR, \
	       msg2, 450, MPI_CHAR, ROOT_ID, MPI_COMM_WORLD);
  }

  MPI_Finalize();
  return 0;
}

