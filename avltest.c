/*
 * avltest.c 
 * From http://www.martinbroadhurst.com/avl-tree-in-c.html
 *
 */

#define TEST_AVLTREE_PRINT

#include <stdio.h>
#include <string.h>
 
#include <avltree.h>

static int avl_for_each (void* value, void* arg)
{
  arg = arg;
  puts (value);
  return arg ? *(int*)(arg) : 0;
}

static int avl_print (void* value, void* arg)
{
  arg = arg;
  puts (value);
  return arg ? *(int*)(arg) : 0;
}
 
int main(void)
{
    avltree * tree;
    char * result;
    unsigned int e;
    size_t count;
//    char * elements[] = {"orange", "apple", "pear", "grapefruit", "cherry", "plum"};
    char * elements[] = {
       "Gainesville", "Garden Grove", "Garland", "Gastonia", "Gilbert",
       "Glendale", "Grand Prairie", "Grand Rapids", "Grayslake", "Green Bay",
       "GreenBay", "Greensboro", "Greenville", "Gulfport-Biloxi",
       "Aberdeen", "Abilene", "Akron", "Albany", "Albuquerque", "Alexandria",
       "Allentown", "Amarillo", "Anaheim", "Anchorage", "Ann Arbor", "Antioch",
       "Apple Valley", "Appleton", "Arlington", "Arvada", "Asheville",
       "Athens", "Atlanta", "Atlantic City", "Augusta", "Aurora", "Austin",
       "Bakersfield", "Baltimore", "Barnstable", "Baton Rouge", "Beaumont",
       "Bel Air", "Bellevue", "Berkeley", "Bethlehem", "Billings",
       "Birmingham", "Bloomington", "Boise", "Boise City", "Bonita Springs",
       "Boston", "Boulder", "Bradenton", "Bremerton", "Bridgeport", "Brighton",
       "Brownsville", "Bryan", "Buffalo", "Burbank", "Burlington",
       "Dallas", "Daly City", "Danbury", "Davenport", "Davidson County",
       "Dayton", "Daytona Beach", "Deltona", "Denton", "Denver", "Des Moines",
       "Detroit", "Downey", "Duluth", "Durham",
       "Fayetteville", "Fitchburg", "Flint", "Fontana", "Fort Collins",
       "Fort Lauderdale", "Fort Smith", "Fort Walton Beach", "Fort Wayne",
       "Fort Worth", "Frederick", "Fremont", "Fresno", "Fullerton",
       "Hagerstown", "Hampton", "Harlingen", "Harrisburg", "Hartford",
       "Havre de Grace", "Hayward", "Hemet", "Henderson", "Hesperia",
       "Hialeah", "Hickory", "High Point", "Hollywood", "Honolulu", "Houma",
       "Houston", "Howell", "Huntington", "Huntington Beach", "Huntsville",
       "Independence", "Indianapolis", "Inglewood", "Irvine", "Irving",
       "Jackson", "Jacksonville", "Jefferson", "Jersey City", "Johnson City",
       "Joliet",
       "Kailua", "Kalamazoo", "Kaneohe", "Kansas City", "Kennewick", "Kenosha",
       "Killeen", "Kissimmee", "Knoxville",
       "Lacey", "Lafayette", "Lake Charles", "Lakeland", "Lakewood",
       "Lancaster", "Lansing", "Laredo", "Las Cruces", "Las Vegas", "Layton",
       "Leominster", "Lewisville", "Lexington", "Lincoln", "Little Rock",
       "Long Beach", "Lorain", "Los Angeles", "Louisville", "Lowell", "Lubbock",
       "Racine", "Raleigh", "Rancho Cucamonga", "Reading", "Redding", "Reno",
       "Richland", "Richmond", "Richmond County", "Riverside", "Roanoke",
       "Rochester", "Rockford", "Roseville", "Round Lake Beach",
       "Macon", "Madison", "Manchester", "Marina", "Marysville", "McAllen",
       "McHenry", "Medford", "Melbourne", "Memphis", "Merced", "Mesa",
       "Mesquite", "Miami", "Milwaukee", "Minneapolis", "Miramar",
       "Mission Viejo", "Mobile", "Modesto", "Monroe", "Monterey", "Montgomery",
       "Moreno Valley", "Murfreesboro", "Murrieta", "Muskegon", "Myrtle Beach",
       "Naperville", "Naples", "Nashua", "Nashville", "New Bedford",
       "New Haven", "New London", "New Orleans", "New York", "New York City",
       "Newark", "Newburgh", "Newport News", "Norfolk", "Normal", "Norman",
       "North Charleston", "North Las Vegas", "North Port", "Norwalk",
       "Norwich",
       "Cambridge", "Canton", "Cape Coral", "Carrollton", "Cary",
       "Cathedral City", "Cedar Rapids", "Champaign", "Chandler", "Charleston",
       "Charlotte", "Chattanooga", "Chesapeake", "Chicago", "Chula Vista",
       "Cincinnati", "Clarke County", "Clarksville", "Clearwater", "Cleveland",
       "College Station", "Colorado Springs", "Columbia", "Columbus",
       "Concord", "Coral Springs", "Corona", "Corpus Christi", "Costa Mesa",
       "Oakland", "Ocala", "Oceanside", "Odessa", "Ogden", "Oklahoma City",
       "Olathe", "Olympia", "Omaha", "Ontario", "Orange", "Orem", "Orlando",
       "Overland Park", "Oxnard",
       "Palm Bay", "Palm Springs", "Palmdale", "Panama City", "Pasadena",
       "Paterson", "Pembroke Pines", "Pensacola", "Peoria", "Philadelphia",
       "Phoenix", "Pittsburgh", "Plano", "Pomona", "Pompano Beach",
       "Port Arthur", "Port Orange", "Port Saint Lucie", "Port St. Lucie",
       "Portland", "Portsmouth", "Poughkeepsie", "Providence", "Provo",
       "Pueblo", "Punta Gorda",
       "Sacramento", "Saginaw", "Saint Louis", "Saint Paul", "Saint Petersburg",
       "Salem", "Salinas", "Salt Lake City", "San Antonio", "San Bernardino",
       "San Buenaventura", "San Diego", "San Francisco", "San Jose",
       "Santa Ana", "Santa Barbara", "Santa Clara", "Santa Clarita",
       "Santa Cruz", "Santa Maria", "Santa Rosa", "Sarasota", "Savannah",
       "Scottsdale", "Scranton", "Seaside", "Seattle", "Sebastian",
       "Shreveport", "Simi Valley", "Sioux City", "Sioux Falls", "South Bend",
       "South Lyon", "Spartanburg", "Spokane", "Springdale", "Springfield",
       "St. Louis", "St. Paul", "St. Petersburg", "Stamford",
       "Sterling Heights", "Stockton", "Sunnyvale", "Syracuse",
       "Tacoma", "Tallahassee", "Tampa", "Temecula", "Tempe", "Thornton",
       "Thousand Oaks", "Toledo", "Topeka", "Torrance", "Trenton", "Tucson",
       "Tulsa", "Tuscaloosa", "Tyler",
       "El Monte", "El Paso", "Elizabeth", "Elk Grove", "Elkhart", "Erie",
       "Escondido", "Eugene", "Evansville", "Fairfield", "Fargo",
       "Utica",
       "Vallejo", "Vancouver", "Vero Beach", "Victorville", "Virginia Beach",
       "Visalia",
       "Waco", "Warren", "Washington", "Waterbury", "Waterloo", "West Covina",
       "West Valley City", "Westminster", "Wichita", "Wilmington", "Winston",
       "Winter Haven", "Worcester",
       "Yakima", "Yonkers", "York", "Youngstown"
    };

    const unsigned int n = sizeof(elements) / sizeof(const char*);
 
    tree = avltree_create((avl_compare)strcmp, malloc, free);
    printf("avltree_for_add:\n"); 
    for (e = 0; e < n; e++) {
        printf("Add: %s\n", elements[e]); 
        avltree_add(tree, elements[e]);
    }

    printf("\navltree_for_each:\n"); 
    avltree_for_each(tree, avl_for_each, NULL);
    printf("\navltree_find:\n"); 
    for (e = 0; e < n; e++) {
        result = avltree_find(tree, elements[e]);
        if (result) {
            printf("Found: %s\n", result); 
        }
        else {
            printf("Couldn't find %s\n", elements[e]);
        }
    }

    printf("\navltree_walk (pre):\n"); 
    avltree_walk(tree, avl_print, NULL, NULL, NULL);

    printf("\navltree_walk (in):\n"); 
    avltree_walk(tree, NULL, avl_print, NULL, NULL);

    printf("\navltree_walk (post):\n"); 
    avltree_walk(tree, NULL, NULL, avl_print, NULL);

    {
        int rc = 1;
        printf("\navltree_walk (pre):\n");
        avltree_walk(tree, avl_print, NULL, NULL, &rc);
    
        printf("\navltree_walk (in):\n");
        avltree_walk(tree, NULL, avl_print, NULL, &rc);
    
        printf("\navltree_walk (post):\n");
        avltree_walk(tree, NULL, NULL, avl_print, &rc);
    }

    printf("\navltree_next:\n"); 
    result = avltree_next(tree, elements[0]);
    for (e = 0; e < n; e++) {
        result = avltree_next(tree, elements[e]);
        if (result) {
            printf("Next of %s: %s\n", elements[e], result);
        }
        else {
            printf("Couldn't find next of %s\n", elements[e]);
        }
    }

    printf("\navltree_prev:\n"); 
    for (e = 0; e < n; e++) {
        result = avltree_prev(tree, elements[e]);
        if (result) {
            printf("Prev of %s: %s\n", elements[e], result);
        }
        else {
            printf("Couldn't find prev of %s\n", elements[e]);
        }
    }

    printf("\navltree_print:\n"); 
    avltree_print(tree, avl_print, NULL);

    printf("\navltree_get_count:\n"); 
    count = avltree_get_count(tree);
    printf("Node number: %d\n", (int)count);

    printf("\navltree_min:\n");
    result = avltree_min(tree);
    if (result) {
        printf("Min: %s\n", result);
    }
    else {
        printf("Couldn't find min\n");
    }

    printf("\navltree_max:\n");
    result = avltree_max(tree);
    if (result) {
        printf("Max: %s\n", result);
    }
    else {
        printf("Couldn't find max\n");
    }

    printf("\navltree_remove:\n"); 
    for (e = 0; e < n; e++) {
        result = avltree_remove(tree, elements[e]);
        if (result) {
            printf("Removed: %s\n", result);
        }
        else {
            printf("Couldn't remove %s\n", elements[e]);
        }
    }

    avltree_delete(tree);

    /* Test free data */
    {
#define NUM_OF_ELEMENTS 31
    	int numbers [NUM_OF_ELEMENTS];

    	char* strings[NUM_OF_ELEMENTS];

    	/* Create random sequence */
    	for (e=0; e < NUM_OF_ELEMENTS; e++)
    		numbers[e] = e;

    	for (e=0; e < NUM_OF_ELEMENTS; e++) {
    		strings[e] = malloc(16);
    	}

    	for (e=0; e < NUM_OF_ELEMENTS-1; e++) {
    		int idx = (rand() % (NUM_OF_ELEMENTS-1-e));
    	    sprintf(strings[e], "%d", numbers[idx]);
    	    numbers[idx] = numbers[NUM_OF_ELEMENTS-1-e];
    	}
    	sprintf(strings[e], "%d", numbers[0]);

    	/* Create Tree */
    	tree = avltree_create((avl_compare)strcmp, malloc, free);

    	printf("avltree_for_add:\n");
    	for (e = 0; e < NUM_OF_ELEMENTS; e++) {
    		printf("Add: %s\n", strings[e]);
    		avltree_add(tree, strings[e]);
        	avltree_print(tree, avl_print, NULL);
    	}

    	printf("\navltree_get_count:\n");
    	count = avltree_get_count(tree);
    	printf("Node number: %d\n", (int)count);

    	printf("\navltree_print:\n");
    	avltree_print(tree, avl_print, NULL);

    	printf("\navltree_remove:\n");
    	for (e = 0; e < NUM_OF_ELEMENTS; e++) {
    		result = avltree_remove(tree, strings[e]);
            printf("Removed: %s\n", result);
            free (result);
        	avltree_print(tree, avl_print, NULL);
    	}
        avltree_delete(tree);
    }

    return 0;
}
