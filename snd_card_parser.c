/* snd_card_parser.c
**
** Copyright 2023, The Android Open Source Project
**
** Redistribution and use in source and binary forms, with or without
** modification, are permitted provided that the following conditions are met:
**     * Redistributions of source code must retain the above copyright
**       notice, this list of conditions and the following disclaimer.
**     * Redistributions in binary form must reproduce the above copyright
**       notice, this list of conditions and the following disclaimer in the
**       documentation and/or other materials provided with the distribution.
**     * Neither the name of The Android Open Source Project nor the names of
**       its contributors may be used to endorse or promote products derived
**       from this software without specific prior written permission.
**
** THIS SOFTWARE IS PROVIDED BY The Android Open Source Project ``AS IS'' AND
** ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
** IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
** ARE DISCLAIMED. IN NO EVENT SHALL The Android Open Source Project BE LIABLE
** FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
** DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
** SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
** CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
** LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
** OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH
** DAMAGE.
*/

//#define LOG_NDEBUG 0

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include "snd_utils.h"

#define DSHARE_LIB_NAME     "librkplugin.so"

struct card_node {
    struct card *next;
    char *indexstr;
    char *name;
    char *device_name;
};

struct dev_node {

    char *name;
};

void* snd_card_def_get_card (unsigned int card)
{
    struct card_node *node;
    node = calloc(1, sizeof(struct card_node));
    if (!node)
        return NULL;

    return node;
}

void snd_card_def_put_card (void *card)
{
    if (card != NULL)
        free(card);

    return ;
}

void* snd_card_def_get_node (void *card, unsigned int id, int type)
{
    struct dev_node *node;

    node = calloc(1, sizeof(struct dev_node));
    if (!node)
        return NULL;

    node->name = calloc(1, strlen(DSHARE_LIB_NAME) +1);
    strncpy(node->name, DSHARE_LIB_NAME, strlen(DSHARE_LIB_NAME));

    return node;
}

int snd_card_def_get_int (void *node, const char *prop, int *val)
{

    if (strcmp("type", prop) == 0)
        *val = SND_NODE_TYPE_PLUGIN;
    else
        *val = SND_NODE_TYPE_INVALID;

    return 0;
}

int snd_card_def_get_str (void *node, const char *prop, char **val)
{
    struct dev_node *n = (struct dev_node *)node;

    *val = n->name;
    return 0;
}

