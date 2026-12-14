#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

#define VLEN 20
#define ROOTID 0

#define TAG1   1000
#define TAG2   2000
#define TAG3   3000

int main(int argc, char **argv) {
  int k;
  int nproc, myId;
  MPI_Status status;
  int vlen = VLEN;
  int llen;
  double *x, *y;
  double sum = 0, lsum;
  
  MPI_Init(&argc, &argv);
  MPI_Comm_size(MPI_COMM_WORLD, &nproc);
  MPI_Comm_rank(MPI_COMM_WORLD, &myId);
  
  /* Pretpostavimo da je nproc visekratnik od vlen */
  llen = vlen/nproc;
  
  if (myId == ROOTID) { // ROOT generira cijele vektore
    x = (double *)malloc(vlen*sizeof(double));
    y = (double *)malloc(vlen*sizeof(double));
    if (!x || !y) {
      perror("malloc");
      exit(0);
    }
    for (k=0; k<vlen; k++) {
      x[k] = k+1;
      y[k] = vlen-k;
    }
  } else { // Ostali samo alociraju prostor za lokalni dio vektora
    x = (double *)malloc(llen*sizeof(double));
    y = (double *)malloc(llen*sizeof(double));
    if (!x || !y) {
      perror("malloc");
      exit(0);
    }
  }
  
  if (myId == ROOTID) {  // ROOT svakom salje njegov dio vektora
    for (k=1; k<nproc; k++) {
      MPI_Send((void *)&x[k*llen], llen, MPI_DOUBLE, k, \
        TAG1+k, MPI_COMM_WORLD);
      MPI_Send((void *)(y+k*llen), llen, MPI_DOUBLE, k, \
        TAG2+k, MPI_COMM_WORLD);  
    }
  } else {  // Ostali primaju svoj dio od ROOT-a
    MPI_Recv((void *)x, llen, MPI_DOUBLE, ROOTID, \
        TAG1+myId, MPI_COMM_WORLD, &status);
    MPI_Recv((void *)y, llen, MPI_DOUBLE, ROOTID, \
        TAG2+myId, MPI_COMM_WORLD, &status);
  }

  // Rade svi - ukljucujuci ROOT-a
  for (k=0; k<llen; k++)
    sum += x[k]*y[k]; // Obratiti paznju na pokazivace x i y!

  if (myId == ROOTID) {
    for (k=1; k<nproc; k++) {
      MPI_Recv((void *)&lsum, 1, MPI_DOUBLE, k, \
        TAG3+k, MPI_COMM_WORLD, &status);
      sum += lsum;
    }
    printf("sum: %f\n", sum);
  } else {
    MPI_Send((void *)&sum, 1, MPI_DOUBLE, ROOTID, \
      TAG3+myId, MPI_COMM_WORLD);
  }  
  
  free(x);
  free(y);
  MPI_Finalize();

  return 0;
}
