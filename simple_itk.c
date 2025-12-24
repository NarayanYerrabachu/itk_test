/*
 * Simple ITK Program for Siemens Teamcenter
 *
 * This program demonstrates basic ITK operations:
 * - Login to Teamcenter
 * - Query items
 * - Display results
 * - Logout
 */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/* ITK Header Files */
#include <tc/tc.h>
#include <tccore/item.h>
#include <tccore/aom.h>
#include <pom/pom/pom.h>
#include <tccore/tctype.h>
#include <ae/ae.h>
#include <sa/sa.h>

/* Error handling macro */
#define ITK_CALL(x) {                                           \
    int ifail = (x);                                            \
    if (ifail != ITK_ok) {                                      \
        char *error_msg = NULL;                                 \
        EMH_ask_error_text(ifail, &error_msg);                  \
        printf("ERROR: %s\n", error_msg);                       \
        if (error_msg) MEM_free(error_msg);                     \
        return ifail;                                           \
    }                                                           \
}

int main(int argc, char *argv[])
{
    int status = ITK_ok;
    char *user = NULL;
    char *password = NULL;
    char *group = NULL;

    /* Variables for query */
    int n_items = 0;
    tag_t *items = NULL;

    printf("===========================================\n");
    printf("Simple ITK Program for Teamcenter\n");
    printf("===========================================\n\n");

    /* Check command line arguments */
    if (argc < 4) {
        printf("Usage: %s <username> <password> <group>\n", argv[0]);
        printf("Example: %s infodba infodba dba\n", argv[0]);
        return 1;
    }

    user = argv[1];
    password = argv[2];
    group = argv[3];

    /* Initialize ITK */
    printf("Initializing ITK...\n");
    ITK_CALL(ITK_init_module(user, password, group));
    printf("✓ ITK initialized successfully\n\n");

    /* Get current user */
    tag_t user_tag = NULLTAG;
    char *current_user = NULL;
    ITK_CALL(SA_ask_current_user(&user_tag));
    ITK_CALL(SA_ask_user_person_name2(user_tag, &current_user));
    printf("Logged in as: %s\n", current_user);
    if (current_user) MEM_free(current_user);

    /* Query Items - Find all items of type "Item" */
    printf("\nQuerying items in database...\n");

    const char *query_names[] = {"Type"};
    const char *query_values[] = {"Item"};

    ITK_CALL(ITEM_find_items_by_key_attributes(
        1,                  /* Number of search criteria */
        query_names,        /* Attribute names */
        query_values,       /* Attribute values */
        &n_items,          /* Number of items found */
        &items             /* Array of item tags */
    ));

    printf("Found %d items\n\n", n_items);

    /* Display first 10 items */
    int display_count = (n_items < 10) ? n_items : 10;
    printf("Displaying first %d items:\n", display_count);
    printf("%-40s %-20s %-20s\n", "Item ID", "Type", "Name");
    printf("============================================================"
           "====================\n");

    for (int i = 0; i < display_count; i++) {
        char *item_id = NULL;
        char *item_name = NULL;
        char *item_type = NULL;

        /* Get item properties */
        ITK_CALL(ITEM_ask_id2(items[i], &item_id));
        ITK_CALL(ITEM_ask_name2(items[i], &item_name));
        ITK_CALL(AOM_ask_value_string(items[i], "object_type", &item_type));

        printf("%-40s %-20s %-20s\n", item_id, item_type, item_name);

        /* Free memory */
        if (item_id) MEM_free(item_id);
        if (item_name) MEM_free(item_name);
        if (item_type) MEM_free(item_type);
    }

    /* Free item array */
    if (items != NULL) {
        MEM_free(items);
    }

    printf("\n===========================================\n");
    printf("Program completed successfully\n");
    printf("===========================================\n");

    /* Exit ITK */
    ITK_CALL(ITK_exit_module(TRUE));

    return ITK_ok;
}
