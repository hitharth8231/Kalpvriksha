int minimumMoves(int grid_count, char** grid, int startX, int startY, int goalX, int goalY) {

    int n = grid_count;

    int *queueX = malloc(n*n*sizeof(int));
    int *queueY = malloc(n*n*sizeof(int));

    int *dist = malloc(n*n*sizeof(int));

    for(int i = 0; i < n*n; i++)
        dist[i] = -1;

    int front = 0;
    int rear = 0;

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    queueX[rear] = startX;
    queueY[rear] = startY;
    rear++;

    dist[startX*n + startY] = 0;

    while(front < rear)
    {
        int x = queueX[front];
        int y = queueY[front];
        front++;

        if(x == goalX && y == goalY)
            break;

        for(int d = 0; d < 4; d++)
        {
            int nx = x + dx[d];
            int ny = y + dy[d];

            while(nx >= 0 && nx < n &&
                  ny >= 0 && ny < n &&
                  grid[nx][ny] == '.')
            {
                if(dist[nx*n + ny] == -1)
                {
                    dist[nx*n + ny] = dist[x*n + y] + 1;

                    queueX[rear] = nx;
                    queueY[rear] = ny;
                    rear++;
                }

                nx += dx[d];
                ny += dy[d];
            }
        }
    }

    int answer = dist[goalX*n + goalY];

    free(queueX);
    free(queueY);
    free(dist);

    return answer;
}

