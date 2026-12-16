#include <stdio.h>
#include <mpi.h>

int main(int argc, char **argv) {
  int myId, nProc;

  MPI_Init(&argc, &argv);
  MPI_Comm_size(MPI_COMM_WORLD, &nProc);
  MPI_Comm_rank(MPI_COMM_WORLD, &myId);

  printf("Ukupno procesa: %d \t my id: %d\n", nProc, myId);

  MPI_Finalize();
  return 0;
}

