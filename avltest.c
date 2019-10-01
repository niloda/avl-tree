#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include "avltree.h"

#define N (1024)
#define MULTIPLIER (97)

typedef struct TestNode
{
	AvlNode node;
	char*   string;
} TestNode;

static int __for_each(const AvlNode* node, void* arg)
{
  arg = arg;
  puts ((((TestNode*)node)->string));
//  puts (node->data);
  return arg ? *(int*)(arg) : 0;
}

static int __print (const AvlNode* node, void* arg)
{
  arg = arg;
  puts ((((TestNode*)node)->string));
//  puts (node->data);
  return arg ? *(int*)(arg) : 0;
}

static int __compare (const AvlNode* node, const void* key)
{
  return strcmp ( (((TestNode*)node)->string), key);
//  return strcmp ( node->data, key);
}

int
main(int argc, char **argv)
{
    AvlTree tree = AVL_EMPTY;
    AvlNode* result;
    int i, e;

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

    printf("avlInsert:\n");
    for (e = 0; e < n; e++) {
    	TestNode* node = malloc(sizeof(TestNode));
    	memset (node, 0, sizeof(*node));
        printf("Add: %s\n", elements[e]);
    	node->string = elements[e];
    	avlInsert(&tree, (AvlNode*)node, elements[e], __compare);
    }

    avlTreeSanityCheck(tree);

    avlPrint (tree, __print, NULL);
    printf("height %d\n", avlTreeHeightGet(tree));

    printf("\navltree_walk (pre):\n");
    avlTreeWalk(tree, __print, NULL, NULL, NULL);

    printf("\navltree_walk (in):\n");
    avlTreeWalk(tree, NULL, __print, NULL, NULL);

    printf("\navltree_walk (post):\n");
    avlTreeWalk(tree, NULL, NULL, __print, NULL);

    printf("\navlNextGet:\n");
    for (e = 0; e < n; e++) {
        result = avlNextGet(tree, elements[e], __compare);
        if (result) {
            printf("Next of %s: %s\n", elements[e], ((TestNode*)result)->string);
        }
        else {
            printf("Couldn't find next of %s\n", elements[e]);
        }
    }

    printf("\navlNextGet:\n");
    result = avlNextGet(tree, "", __compare);
    if (result) {
        printf("Next of \"\": %s\n", ((TestNode*)result)->string);
    }
    else {
        printf("Couldn't find next of %s\n", elements[e]);
    }

    printf("\navlPrevGet:\n");
    for (e = 0; e < n; e++) {
        result = avlPrevGet(tree, elements[e], __compare);
        if (result) {
            printf("Prev of %s: %s\n", elements[e], ((TestNode*)result)->string);
        }
        else {
            printf("Couldn't find prev of %s\n", elements[e]);
        }
    }

    printf("\navlFirstGet:\n");
    result = avlFirstGet(tree);
    if (result) {
        printf("  First: %s\n", ((TestNode*)result)->string);
    }
    else {
        printf("Couldn't find min\n");
    }

    printf("\navlLastGet:\n");
    result = avlLastGet(tree);
    if (result) {
        printf("Max: %s\n", ((TestNode*)result)->string);
    }
    else {
        printf("Couldn't find max\n");
    }

    printf("\navlSearch:\n");
    for (e = 0; e < n; e++) {
        result = avlSearch(tree, elements[e], __compare);
        if (result) {
            printf("Found: %s\n", ((TestNode*)result)->string);
        }
        else {
            printf("Couldn't find %s\n", elements[e]);
        }
    }
    result = avlSearch(tree, "NotToBeFound", __compare);
    if (result) {
        printf("Found: %s\n", ((TestNode*)result)->string);
    }
    else {
        printf("Couldn't find %s\n", "NotToBeFound");
    }

    printf("\navlDelete:\n");
    for (e = 0; e < n; e++) {
        result = avlDelete(&tree, elements[e], __compare);
        printf("Removed: %s\n", ((TestNode*)result)->string);
        free (result);
//      avlPrint(tree, __print, NULL);
    }

    avlTreeSanityCheck(tree);

#if 0
    for(i = 0; i < N-1; i++) {
        avlDeleteMin(&t);
    }

    avlSanityCheck(tree);
    avlDestroy(t);
#endif

    return 0;
}

