#include <mpi.h>
#include <stdio.h>

#define ROOT_ID   0
#define TAG_0     1000
#define TAG_1     2000

int main(int argc, char *argv[]) {
  int myId, nProcs, nameLen, src;
  char pName[200], rootName[200], msg2[500];
  MPI_Status status;

  /* Inicijalizacija */
  MPI_Init(&argc, &argv);   /* Inicijalizacija MPI okruzenja */
  MPI_Comm_size(MPI_COMM_WORLD, &nProcs);  /* Broj procesa */
  MPI_Comm_rank(MPI_COMM_WORLD, &myId);   /* proces ID */

  MPI_Get_processor_name(pName, &nameLen); /* Ime racunala - NEPOTREBNO */

  /* 0 upisuje svoje ime (ime racunala) */
  if (myId == ROOT_ID)
    sprintf(rootName, "%s", pName);

  MPI_Barrier(MPI_COMM_WORLD); /* Sinhronizacija procesa */

  /* Kolektivna komunikacija */
  /* Nakon izvrsenja sljedece naredbe svi procesi u bufferu rootName */
  /* imaju istu vrijednost koju je u bufferu prije izvrsenja naredbe */
  /* imao proces 0 */
  MPI_Bcast(rootName, 200, MPI_CHAR, 0, MPI_COMM_WORLD);

  if (myId == ROOT_ID) {
    /* ROOT info ispis */
    printf(" %s (ROOT)\n", rootName);    
    printf(" ----------------------------------------\n");
    /* 0 prima prvo od 1, zatim od 2 itd. (u petlji) */
    for (src=1; src<nProcs; src++) {
      /* Primanje poruke */
      MPI_Recv(msg2, 500, MPI_CHAR, src, TAG_0+src, \
	MPI_COMM_WORLD, &status);
      /* Samo 0 pise na ekran primljene poruke */
      printf ("%s\n", msg2);
    }
  } else {
    /* Poruka se upisuje u varijablu msg2 */
    sprintf(msg2, " [%d] %s, ROOT: %s", myId, pName, rootName);
    /* Komunikacija 1 na 1 (salje se msg2) */
    MPI_Send((void *)msg2, 500, MPI_CHAR, 0, TAG_0+myId, MPI_COMM_WORLD);
  }

  MPI_Finalize();   /* Oslobadjanje resursa */
  return 0;
}
