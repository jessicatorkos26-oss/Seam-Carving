#include "seamcarving.h"
#include <stdlib.h> 
#include <stdio.h> 
#include <math.h>
#include <stdint.h>
#define fmin3(a, b, c) fmin(a, fmin(b, c))

void calc_energy(struct rgb_img *im, struct rgb_img **grad) {
    create_img(grad, im->height, im->width);
    for(int y = 0; y < im->height; y++){
        for(int x = 0; x < im->width; x++){
            int rx = get_pixel(im, y, (x + 1) % im->width, 0) - get_pixel(im, y, (x-1 + im->width) % im->width, 0);
            int gx = get_pixel(im, y, (x + 1) % im->width, 1) - get_pixel(im, y, (x-1 + im->width) % im->width, 1);
            int bx = get_pixel(im, y, (x + 1) % im->width, 2) - get_pixel(im, y, (x-1 + im->width) % im->width, 2);


            int ry = get_pixel(im, (y + 1) % im->height, x, 0) - get_pixel(im, (y - 1 + im->height) % im->height, x, 0);
            int gy = get_pixel(im, (y + 1) % im->height, x, 1) - get_pixel(im, (y - 1 + im->height) % im->height, x, 1);
            int by = get_pixel(im, (y + 1) % im->height, x, 2) - get_pixel(im, (y - 1 + im->height) % im->height, x, 2);

            int delta_x_sq = (rx * rx) + (gx * gx) + (bx * bx);
            int delta_y_sq = (ry * ry) + (gy * gy) + (by * by); 

            double energy = sqrt(delta_x_sq + delta_y_sq);
            uint8_t final_energy = (uint8_t)(energy / 10);
            set_pixel(*grad, y, x, final_energy, final_energy, final_energy);
        }
    }
}

void dynamic_seam(struct rgb_img *grad, double **best_arr){
    int h = grad->height;
    int w = grad->width;
    *best_arr = (double*)malloc(h * w * sizeof(double));
    for (int j = 0; j < w; j++){
        (*best_arr)[j] = get_pixel(grad, 0, j, 0);
    }
    for (int i = 1; i < h; i++){
        for (int k = 0; k < w; k++){
            if (k == 0){
                (*best_arr)[i * w + k] = get_pixel(grad, i, k, 0) + fmin((*best_arr)[(i-1) * w + k], (*best_arr)[(i-1) * w + (k+1)]);
            }
            else if (k == w - 1){
                (*best_arr)[i * w + k] = get_pixel(grad, i, k, 0) + fmin((*best_arr)[(i-1) * w + (k-1)], (*best_arr)[(i-1) * w + k]);
            }
            else{
                (*best_arr)[i * w + k] = get_pixel(grad, i, k, 0) + fmin3((*best_arr)[(i-1) * w + (k-1)], (*best_arr)[(i-1) * w + k], (*best_arr)[(i-1) * w + (k+1)]);
            }
        }
    }
}

void recover_path(double *best, int height, int width, int **path){
    *path = (int*)malloc(sizeof(int) * height);
    double minimum = best[(height - 1) * width];
    int min_idx = 0;
    for (int last_row = 0; last_row < width; last_row++){
        if (best[(height - 1) * width + last_row] < minimum){
            minimum = best[(height - 1) * width + last_row];
            min_idx = last_row;
        }
    }
    (*path)[height - 1] = min_idx;
    int cur_idx;
    for (int row = height - 2; row >= 0; row--){
        cur_idx = (*path)[row + 1];
        min_idx = cur_idx;
        minimum = best[row * width + cur_idx];
        if (cur_idx > 0){
            if (best[row * width + (cur_idx - 1)] < minimum){
                minimum = best[row * width + (cur_idx - 1)];
                min_idx = cur_idx - 1;
            }
        }
        if (cur_idx < width - 1){
            if (best[row * width + (cur_idx + 1)] < minimum){
                minimum = best[row * width + (cur_idx + 1)];
                min_idx = cur_idx + 1;
            }
        }
        (*path)[row] = min_idx;
    }
}

void remove_seam(struct rgb_img *src, struct rgb_img **dest, int *path){
    create_img(dest, src->height, src->width - 1);
    for (int y = 0; y < src->height; y++){
        int new_x = 0;
        for (int x = 0; x < src->width; x++){
            if (x != path[y]){
                int r = get_pixel(src, y, x, 0);
                int g = get_pixel(src, y, x, 1);
                int b = get_pixel(src, y, x, 2);
                set_pixel(*dest, y, new_x, r, g, b);
                new_x += 1;
            }
        }
    }
}

