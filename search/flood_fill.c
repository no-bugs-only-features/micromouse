/**
 * @file flood_fill.c
 * @brief Full and modified flood fill algorithm implementation.
 * @author Dylan Wright (no-bugs-only-features)
 * @version 0.1
 * @date 2026-11-11
 */
#include <stdlib.h>
#include <stdint.h>

#include "flood_fill.h"
#include "maze.h"
#include "priority_queue.h"


void fullFlood(Maze maze, int size, CellID start, CellID *targets, int targets_c, uint16_t* dist) {
    for (int i = 0; i < size * size; i++) {
        dist[i] = UINT16_MAX;
    }

    uint16_t priority = 0;

    PriorityQueue *pq = createPriorityQueue(size);
    for (int i = 0; i < targets_c; i++) {
        CellID t = targets[i];
        dist[t] = 0;
        enqueue(pq, t, priority++);
    }

    while(!isEmpty(pq)) {
        CellID u = dequeue(pq);
        CellID neighbors[4];
        int neighbors_c = getNeighbors(maze, size, u, neighbors);
        for (int i = 0; i < neighbors_c; i++) {
            CellID n = neighbors[i];
            if (dist[n] == UINT16_MAX) {
                dist[n] = dist[u] + 1;
                enqueue(pq, n, priority++);
            }
        }
    }

    destroyPriorityQueue(pq);
}


void modifiedFlood(Maze maze, int size, CellID start, CellID *targets, int targets_c, uint16_t* dist) {
    CellID *stack = malloc(size * size * sizeof(CellID));
    int stack_c = 0;
    stack[stack_c++] = start;

    while(stack_c > 0) {
        CellID u = stack[--stack_c];
        
        bool is_target = false;
        for (int i = 0; i < targets_c; i++) {
            if (u == targets[i]) {
                is_target = true;
                break;
            }
        }

        if (is_target)
            continue;

        CellID neighbors[4];
        int neighbors_c = getNeighbors(maze, size, u, neighbors);
        CellID min_neighbor = neighbors[0];
        for (int i = 1; i < neighbors_c; i++) {
            CellID n = neighbors[i];
            if (dist[n] < dist[min_neighbor])
                min_neighbor = n;
        }
        
        if (dist[u] != dist[min_neighbor] + 1) {
            dist[u] = dist[min_neighbor] + 1;
            for (int i = 0; i < neighbors_c; i++) {
                stack[stack_c++] = neighbors[i];
            }
        }
    }

    free(stack);
}