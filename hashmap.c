#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TABLE_SIZE 1000


 struct Entry {
   char * key;
   void * value;
 };

 struct Bucket {
   struct Entry * entries[TABLE_SIZE];
   int length;
 };

 struct Dictionary {
   struct Bucket * buckets[TABLE_SIZE];
   int length;
 };


 int hash_string_by_char (char* str) {

     int s = 0;

     while (*str != '\0') {

         s += *str;

         str++;

     }

     return s;

 };

 struct Dictionary make_dictionary () {

     struct Dictionary d = {0};

     return d;

 };

 char* get_data_dictionary (struct Dictionary * dictionary, char* field) {

     int index = hash_string_by_char(field) % TABLE_SIZE;

     if (dictionary->buckets[index] == NULL) return 0;

     for (int i = 0; i < dictionary->buckets[index]->length; i++) {

         if (dictionary->buckets[index]->entries[i] != NULL) {

             if (strcmp(dictionary->buckets[index]->entries[i]->key, field) == 0) {

                 return dictionary->buckets[index]->entries[i]->value;

             }

         }

     }

     return NULL;

 };

 int add_data_dictionary (struct Dictionary * dictionary, char* field, void* value) {

     int index = hash_string_by_char(field) % TABLE_SIZE;

     struct Entry entry = {field, value};

     struct Entry * pEntry = malloc(sizeof(entry));

     *pEntry = entry;

     if (dictionary->buckets[index] == NULL) {

         struct Bucket bucket = {0};

         struct Bucket * pBucket = malloc(sizeof(bucket));

         bucket.entries[0] = pEntry;

         bucket.length++;

         *pBucket = bucket;

         dictionary->buckets[index] = pBucket;

         return 1;

     }

     for (int i = 0; i < dictionary->buckets[index]->length; i++) {

         if (strcmp(dictionary->buckets[index]->entries[i]->key, field) == 0) return 0;

         if (dictionary->buckets[index]->entries[i] == NULL) {

             dictionary->buckets[index]->entries[i] = pEntry;

             dictionary->buckets[index]->length++;

             return 1;

         }

     }

     return 0;

 };

 int update_data_dictionary (struct Dictionary * dictionary, char * field, void * value) {

     int index = hash_string_by_char(field) % TABLE_SIZE;

     if (dictionary->buckets[index] == NULL) return 0;

     for (int i = 0; i < dictionary->buckets[index]->length; i++) {

         if (dictionary->buckets[index]->entries[i] != NULL) {

             if (strcmp(dictionary->buckets[index]->entries[i]->key, field) == 0) {

                 dictionary->buckets[index]->entries[i]->key = field;

                 dictionary->buckets[index]->entries[i]->value = value;

                 return 1;

             }

         }

     }


     return 0;

 };

 int delete_data_dictionary (struct Dictionary * dictionary, char * field) {

     int index = hash_string_by_char(field) % TABLE_SIZE;

     if (dictionary->buckets[index] == NULL) return 0;

     for (int i = 0; i < dictionary->buckets[index]->length; i++) {

         if (dictionary->buckets[index]->entries[i] == NULL) return 0;

         if (strcmp(dictionary->buckets[index]->entries[i]->key, field) == 0) {

             free(dictionary->buckets[index]->entries[i]);

             dictionary->buckets[index]->entries[i] = NULL;

             dictionary->buckets[index]->length--;

             if (dictionary->buckets[index]->length == 0) {

                 free(dictionary->buckets[index]);

                 dictionary->buckets[index] = NULL;

             }

             return 1;

         }

     }

     return 0;

 };

 int main (int argc, char** argv) {

     struct Dictionary person1 = make_dictionary();

     add_data_dictionary(&person1, "name", argv[1]);

     add_data_dictionary(&person1, "age", argv[2]);

     char* name = get_data_dictionary(&person1, "name");

     char* age = get_data_dictionary(&person1, "age");

     printf("Name: %s\n", name);

     printf("Age: %s\n", age);

     update_data_dictionary(&person1, "name", "Only César");

     name = get_data_dictionary(&person1, "name");

     printf("New name: %s\n", name);

     delete_data_dictionary(&person1, "age");

     return 0;

 };
