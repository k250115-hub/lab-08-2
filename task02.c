#include <stdio.h>

int main() {
    int A[5][5], B[5][5];
    int i, j, k, n, m;
    int square, zero = 1, identity = 1, diagonal = 1, scalar = 1;
    int upper = 1, lower = 1, symmetric = 1, skew = 1;
    int singular = 0, equal = 1, rowMatrix = 0, columnMatrix = 0;
    int nullMatrix = 1, idempotent = 1, nilpotent = 1;
    int det = 0, scalarValue;

    printf("Enter rows and columns (max 5): ");
    scanf("%d %d", &n, &m);

    printf("Enter matrix elements:\n");
    for(i=0;i<n;i++)
        for(j=0;j<m;j++)
            scanf("%d",&A[i][j]);

    square = (n==m);

    for(i=0;i<n;i++){
        for(j=0;j<m;j++){
            if(A[i][j]!=0){
                zero=0;
                nullMatrix=0;
            }
            if(square){
                if(i!=j && A[i][j]!=0) diagonal=0;
                if(i<j && A[i][j]!=0) lower=0;
                if(i>j && A[i][j]!=0) upper=0;
                if(A[i][j]!=-A[j][i]) skew=0;
                if(A[i][j]!=A[j][i]) symmetric=0;
            }
        }
    }

    if(square){
        scalarValue=A[0][0];
        for(i=0;i<n;i++){
            for(j=0;j<n;j++){
                if(i==j){
                    if(A[i][j]!=1) identity=0;
                    if(A[i][j]!=scalarValue) scalar=0;
                } else {
                    if(A[i][j]!=0){
                        identity=0;
                        scalar=0;
                    }
                }
            }
        }
    } else {
        identity=diagonal=scalar=upper=lower=symmetric=skew=0;
    }

    if(n==1) rowMatrix=1;
    if(m==1) columnMatrix=1;

    if(square && n==2){
        det=A[0][0]*A[1][1]-A[0][1]*A[1][0];
        if(det==0) singular=1;
    }
    if(square && n==3){
        det = A[0][0]*(A[1][1]*A[2][2]-A[1][2]*A[2][1])
            - A[0][1]*(A[1][0]*A[2][2]-A[1][2]*A[2][0])
            + A[0][2]*(A[1][0]*A[2][1]-A[1][1]*A[2][0]);
        if(det==0) singular=1;
    }

    if(square){
        int C[5][5];
        for(i=0;i<n;i++)
            for(j=0;j<n;j++){
                C[i][j]=0;
                for(k=0;k<n;k++)
                    C[i][j]+=A[i][k]*A[k][j];
            }

        for(i=0;i<n;i++)
            for(j=0;j<n;j++){
                if(C[i][j]!=A[i][j]) idempotent=0;
                if(C[i][j]!=0) nilpotent=0;
            }
    } else {
        idempotent=nilpotent=0;
    }

    printf("\nMatrix Types:\n");

    if(square) printf("Square Matrix\n");
    else printf("Rectangular Matrix\n");
    if(zero) printf("Zero Matrix\n");
    if(identity) printf("Identity Matrix\n");
    if(diagonal) printf("Diagonal Matrix\n");
    if(scalar) printf("Scalar Matrix\n");
    if(upper) printf("Upper Triangular Matrix\n");
    if(lower) printf("Lower Triangular Matrix\n");
    if(symmetric) printf("Symmetric Matrix\n");
    if(skew) printf("Skew-Symmetric Matrix\n");
    if(square){
        if(singular) printf("Singular Matrix\n");
        else printf("Non-Singular Matrix\n");
    }
    if(rowMatrix) printf("Row Matrix\n");
    if(columnMatrix) printf("Column Matrix\n");
    if(nullMatrix) printf("Null Matrix\n");
    if(idempotent) printf("Idempotent Matrix\n");
    if(nilpotent) printf("Nilpotent Matrix\n");

    if(square){
        printf("\nEnter another matrix to check equality:\n");
        for(i=0;i<n;i++)
            for(j=0;j<m;j++)
                scanf("%d",&B[i][j]);

        for(i=0;i<n;i++)
            for(j=0;j<m;j++)
                if(A[i][j]!=B[i][j]) equal=0;

        if(equal) printf("Equal Matrix\n");
        else printf("Not Equal Matrix\n");
    }

    return 0;
}