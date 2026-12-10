
#include <stdio.h>

int main()
{
    int n, loss, i;
    float Tt, Tp, t = 0, timeout, arrival, ack;

    printf("Enter number of frames: ");
    scanf("%d", &n);

    printf("Enter Tt and Tp: ");
    scanf("%f%f", &Tt, &Tp);

    printf("Enter lost frame (0 for no loss): ");
    scanf("%d", &loss);

    timeout = 2 * Tt + 2 * Tp;

    for(i = 1; i <= n; i++)
    {
        printf("\nSending frame %d at time %.2f\n", i, t);

        printf("Timer starts: %.2f\n", t + timeout);

        arrival = t + Tt + Tp;
        ack = t + Tt + 2 * Tp;

        if(i == loss)
        {
            printf("Frame %d lost!\n", i);

            printf("Timeout at %.2f\n", t + timeout);

            t = t + timeout;

            printf("Retransmitting frame %d at %.2f\n", i, t);

            arrival = t + Tt + Tp;
            ack = t + Tt + 2 * Tp;
        }

        printf("Receiver gets frame at %.2f\n", arrival);
        printf("ACK received by sender at %.2f\n", ack);

        t = ack;
    }

    printf("\nTotal transmission time: %.2f\n", t);

    return 0;
}
