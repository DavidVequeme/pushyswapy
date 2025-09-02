/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dvidal <dvidal@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 12:23:04 by dvidal            #+#    #+#             */
/*   Updated: 2025/09/02 12:42:53 by dvidal           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void push_b(t_var *program)
{
    t_list *temp_a;

    temp_a = program->a.lst;
    program->a.lst = program->a.lst->next;
    if(program->a.lst  != NULL)
        program->a.lst->prev = NULL;
    temp_a->next = program->b.lst;
    if(program->b.lst != NULL)
        program->b.lst->prev = temp_a;
    program->b.lst = temp_a;
    program->b.size++;
    program->a.size--;
}

void push_a(t_var *program)
{
    t_list *temp_b;

    temp_b = program->b.lst;
    program->b.lst = program->b.lst->next;
    if(program->b.lst  != NULL)
        program->b.lst->prev = NULL;
    temp_b->next = program->a.lst;
    if(program->b.lst != NULL)
        program->a.lst->prev = temp_b;
    program->a.lst = temp_b;
    program->a.size++;
    program->b.size--;
}

void rev_rot_a(t_var *program)
{
    t_list *last;

    last = lst_last(program->a.lst);
    last->prev->next = NULL;
    last->prev =NULL;
    last->next = program->a.lst;
    program->a.lst = last;
}

void rev_rot_b(t_var *program)
{
    t_list *last;

    last = lst_last(program->b.lst);
    last->prev->next = NULL;
    last->prev = NULL;
    last->next = program->b.lst;
    program->b.lst->prev = last; 
    program->b.lst = last;
    
}

void rot_a(t_var *program)
{
    t_list *first;

    first = program->a.lst;
    program->a.lst->next->prev = NULL;
    program->a.lst = first->next;
    first->prev = lst_last(program->a.lst);
    first->prev->next = first;
    first->next = NULL;
}

void rot_b(t_var *program)
{
    t_list *first;

    first = program->b.lst;
    program->b.lst->next->prev = NULL;
    program->b.lst = first->next;
    first->prev = lst_last(program->b.lst);
    first->prev->next = first;
    first->next = NULL;
}

void swap_b(t_var *program)
{
    int  ref;

    ref = program->b.lst->n;
    program->b.lst->n = program->b.lst->next->n;
    program->b.lst->next->n = ref;

}

void swap_a(t_var *program)
{
    int  ref;

    ref = program->a.lst->n;
    program->a.lst->n = program->a.lst->next->n;
    program->a.lst->next->n = ref;

}

void swap_both(t_var *program)
{
    swap_a(program);
    swap_b(program);
}

void rot_both(t_var *program)
{
    rot_a(program);
    rot_b(program);
}

void rev_rot_both(t_var *program)
{
    rev_rot_a(program);
    rev_rot_b(program);
}

int max(t_var *program)
{
    int max;
    int i;
    t_list *ref;

    ref = program->a.lst;
    i = 0;
    max = 0;
    while (ref != NULL)
    {
        if (ref->n > max)
            max = ref->n;
        ref = ref->next;
        i++;
    }
    return(max);
}

// fazer uma funcao que checa bit a bit ate a casa binaria, a ultima casa do maior numero (bit_lng) para decidir oque fazer  

void chunk_set(t_var *program)
{
    if (program->lstsize > 400)
        program->chunk_size = 30;
    else if (program->lstsize >= 100)
        program->chunk_size = 10;
    else if (program->lstsize >= 50)
        program->chunk_size = 5;
    else if (program->lstsize >= 10)
        program->chunk_size = program->lstsize / 4;
    else
        program->chunk_size = 4;
}

void chunk_up(t_var *program, int *min, int *max)
{
    *min += *max;
    *max += *max;
    if (*max >= program->lstsize)
        *max = program->lstsize - 3;
}

int p_check(t_var *program)
{
    t_list *ref;
    int check;

    check = program->a.lst->n;
    ref = program->a.lst;
    while (ref->next != NULL)
    {
        ref = ref->next;
        if (check > ref->n)
            return(0);
        check = ref->n;
    }
    return(1);
}



void moves(t_var *program)
{
    int min;
    int max;

    ft_printf("chunk size %d\n",program->chunk_size);
    min = program->chunk_size;
    max = min * 2;
    ft_printf("min : %d\n", min);
    ft_printf("max : %d\n", max);
    while (program->a.size > 3)
    {
        //if (!p_check(program))
            //break ;
        if (program->a.lst->n < max)
        {
            if (program->a.lst->n <= min)
            {
                ft_printf("push_b (min)\n");
                push_b(program);
                if (program->b.size > 1)
                {
                    ft_printf("rot_b\n");
                    rot_b(program);
                }
            }
            else
            {
                ft_printf("push_b\n");
                push_b(program);
            }
        }
        else
            rot_a(program);
        if (program->a.size == (program->lstsize - max))
        {
            chunk_up(program, &min, &max);
            ft_printf("min : %d\n", min);
            ft_printf("max : %d\n", max);
            ft_printf("Chunk up\n");
        }
        dbg_print_stack(*program);
    }
}
