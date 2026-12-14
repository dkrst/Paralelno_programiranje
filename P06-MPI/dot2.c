#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

#define VLEN 20
#define ROOTID 0

#define TAG1   1000
#define TAG2   2000
#define TAG3   3000

int main(int argc, char **argv) {
  int k, i;
  int nproc, myId;
  MPI_Status status;
  int vlen = VLEN;
  int llen;
  double *x, *y;
  double sum = 0, gsum;
  
  MPI_Init(&argc, &argv);
  MPI_Comm_size(MPI_COMM_WORLD, &nproc);
  MPI_Comm_rank(MPI_COMM_WORLD, &myId);
  
  /* Pretpostavimo da je nproc visekratnik od vlen */
  llen = vlen/nproc;

  x = (double *)malloc(llen*sizeof(double));
  y = (double *)malloc(llen*sizeof(double));
  if (!x || !y) {	
    perror("malloc");
    exit(0);
  }
  
  if (myId == ROOTID) {
    for (k=1; k<nproc; k++) {
      // printf("proc: %d\n", k);
      for (i=0; i<llen; i++) {
        x[i] = k*llen + i+1;
        y[i] = (nproc-k)*llen-i;
        // printf("x[i]: %5f, y[i]: %5f\n", x[i], y[i]);
      }
      MPI_Send((void *)x, llen, MPI_DOUBLE, k, \
        TAG1+k, MPI_COMM_WORLD);
      MPI_Send((void *)y, llen, MPI_DOUBLE, k, \
        TAG2+k, MPI_COMM_WORLD);  
    }
    // printf("proc: 0\n");
    for (i=0; i<llen; i++) {
      x[i] = i+1;
      y[i] = vlen-i;
      // printf("x[i]: %5f, y[i]: %5f\n", x[i], y[i]);
    }
  } else {
    MPI_Recv((void *)x, llen, MPI_DOUBLE, ROOTID, \
        TAG1+myId, MPI_COMM_WORLD, &status);
    MPI_Recv((void *)y, llen, MPI_DOUBLE, ROOTID, \
        TAG2+myId, MPI_COMM_WORLD, &status);
  }
  
  for (k=0; k<llen; k++)
    sum += x[k]*y[k];

  /*
  MPI_Reduce(&sum, &gsum, 1, MPI_DOUBLE, MPI_SUM, \
    ROOTID, MPI_COMM_WORLD);
  */
  MPI_Allreduce(&sum ,&gsum, 1, MPI_DOUBLE, MPI_SUM, \
    MPI_COMM_WORLD);
    
  printf("[%2d] gsum: %f\n", myId, gsum);

  free(x);
  free(y);
  MPI_Finalize();

  return 0;
}
