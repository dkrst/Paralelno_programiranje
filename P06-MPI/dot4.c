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
  int llen, mod, lsize, lstart;
  double *x, *y;
  double sum = 0, gsum;
  MPI_Init(&argc, &argv);
  MPI_Comm_size(MPI_COMM_WORLD, &nproc);
  MPI_Comm_rank(MPI_COMM_WORLD, &myId);

  // Bez implicitnih pretpostavki o odnosu vlen i nproc
  llen = vlen/nproc;
  mod = vlen%nproc;

  if (myId == 0) {
    printf("[%d/%d] \t vlen: %d, llen: %d, mod %d\n",	\
	   myId, nproc, vlen, llen, mod);
    printf("------------------------------------------------\n");
    fflush(stdout);
  }

  lsize = myId < mod  ? llen+1 : llen;
  printf("[%d/%d] \t lsize: %d\n", myId, nproc, lsize);  
  fflush(stdout);
 
  x = (double *)malloc(lsize*sizeof(double));
  y = (double *)malloc(lsize*sizeof(double));
  if (!x || !y) {	
    perror("malloc");
    exit(0);
  }

  if (myId == ROOTID) {
    lstart = vlen;
    for (k=nproc-1; k>=0; k--) {
      lsize = k<mod ? llen+1 : llen;
      lstart -= lsize;
      for (i=0; i<lsize; i++) {
	x[i] = lstart + i + 1;
	y[i] = vlen - lstart - i;
      }
      if (k > 0) {
	MPI_Send((void *)x, lsize, MPI_DOUBLE, k,	\
		 TAG1+k, MPI_COMM_WORLD);
	MPI_Send((void *)y, lsize, MPI_DOUBLE, k,	\
		 TAG2+k, MPI_COMM_WORLD);
      }
    }
  } else {
    MPI_Recv((void *)x, lsize, MPI_DOUBLE, ROOTID, \
        TAG1+myId, MPI_COMM_WORLD, &status);
    MPI_Recv((void *)y, lsize, MPI_DOUBLE, ROOTID, \
        TAG2+myId, MPI_COMM_WORLD, &status);
  }

  for (k=0; k<lsize; k++)
    sum += x[k]*y[k];

  MPI_Reduce(&sum, &gsum, 1, MPI_DOUBLE, MPI_SUM, \
    ROOTID, MPI_COMM_WORLD);

  if ( myId == ROOTID)
    printf("[%2d] gsum: %f\n", myId, gsum);
  
  free(x);
  free(y);
  MPI_Finalize();

  return 0;
}
