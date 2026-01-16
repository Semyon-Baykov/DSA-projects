/*
#include <catch2/catch_test_macros.hpp>
#include <iostream>
#include "AdjacencyList.h"

using namespace std;


TEST_CASE("Basic test for errors before submitting to Gradescope", "[simple]") {
  AdjacencyList graph;
  graph.insert_edge("google.com", "gmail.com");
  graph.insert_edge("google.com", "maps.com");
  graph.insert_edge("facebook.com", "ufl.edu");
  graph.insert_edge("ufl.edu", "google.com");
  graph.insert_edge("ufl.edu", "gmail.com");
  graph.insert_edge("maps.com", "facebook.com");
  graph.insert_edge("gmail.com", "maps.com");
  graph.simple_page_rank(2);

  string output = graph.get_page_rank_string();
  string req_output = R"(facebook.com 0.20
gmail.com 0.20
google.com 0.10
maps.com 0.30
ufl.edu 0.20
)";

  REQUIRE(output == req_output);
}

// Thanks for chasemooncheese.github.io/Project2Tester/ for this big test
TEST_CASE("Basic test but with a very big amount of inputs", "[simple]") {
  AdjacencyList graph;
  graph.insert_edge("python.org", "roblox.com");
  graph.insert_edge("openai.com", "aman.com");
  graph.insert_edge("google.com", "getbootstrap.com");
  graph.insert_edge("openai.com", "mozilla.org");
  graph.insert_edge("github.com", "weather.com");
  graph.insert_edge("chase.com", "openai.com");
  graph.insert_edge("stackoverflow.com", "youtube.com");
  graph.insert_edge("disney.com", "samsung.com");
  graph.insert_edge("google.com", "microsoft.com");
  graph.insert_edge("ufl.edu", "facebook.com");
  graph.insert_edge("pcbuildinguf.com", "openai.com");
  graph.insert_edge("instagram.com", "ufl.edu");
  graph.insert_edge("github.com", "chase.com");
  graph.insert_edge("microsoft.com", "instagram.com");
  graph.insert_edge("facebook.com", "python.org");
  graph.insert_edge("stackoverflow.com", "openai.com");
  graph.insert_edge("wikipedia.org", "facebook.com");
  graph.insert_edge("wikipedia.org", "google.com");
  graph.insert_edge("zoom.us", "chase.com");
  graph.insert_edge("google.com", "wikipedia.org");
  graph.insert_edge("openai.com", "google.com");
  graph.insert_edge("github.com", "facebook.com");
  graph.insert_edge("python.org", "facebook.com");
  graph.insert_edge("disney.com", "pcbuildinguf.com");
  graph.insert_edge("weather.com", "zoom.us");
  graph.insert_edge("github.com", "openai.com");
  graph.insert_edge("reactjs.org", "chase.com");
  graph.insert_edge("pcbuildinguf.com", "stackoverflow.com");
  graph.insert_edge("apple.com", "getbootstrap.com");
  graph.insert_edge("pcbuildinguf.com", "roblox.com");
  graph.insert_edge("aman.com", "roblox.com");
  graph.insert_edge("zoom.us", "facebook.com");
  graph.insert_edge("google.com", "github.com");
  graph.insert_edge("reactjs.org", "microsoft.com");
  graph.insert_edge("aman.com", "mozilla.org");
  graph.insert_edge("getbootstrap.com", "aman.com");
  graph.insert_edge("zoom.us", "stackoverflow.com");
  graph.insert_edge("facebook.com", "aman.com");
  graph.insert_edge("zoom.us", "aman.com");
  graph.insert_edge("aman.com", "zoom.us");
  graph.insert_edge("pcbuildinguf.com", "mozilla.org");
  graph.insert_edge("roblox.com", "google.com");
  graph.insert_edge("disney.com", "microsoft.com");
  graph.insert_edge("weather.com", "apple.com");
  graph.insert_edge("github.com", "microsoft.com");
  graph.insert_edge("chase.com", "weather.com");
  graph.insert_edge("pcbuildinguf.com", "python.org");
  graph.insert_edge("facebook.com", "chase.com");
  graph.insert_edge("samsung.com", "disney.com");
  graph.insert_edge("chase.com", "getbootstrap.com");
  graph.insert_edge("instagram.com", "chase.com");
  graph.insert_edge("openai.com", "python.org");
  graph.insert_edge("wikipedia.org", "chase.com");
  graph.insert_edge("samsung.com", "instagram.com");
  graph.insert_edge("facebook.com", "weather.com");
  graph.insert_edge("reactjs.org", "zoom.us");
  graph.insert_edge("youtube.com", "microsoft.com");
  graph.insert_edge("disney.com", "roblox.com");
  graph.insert_edge("roblox.com", "ufl.edu");
  graph.insert_edge("pcbuildinguf.com", "instagram.com");
  graph.insert_edge("microsoft.com", "google.com");
  graph.insert_edge("github.com", "python.org");
  graph.insert_edge("microsoft.com", "github.com");
  graph.insert_edge("roblox.com", "github.com");
  graph.insert_edge("google.com", "apple.com");
  graph.insert_edge("samsung.com", "wikipedia.org");
  graph.insert_edge("openai.com", "instagram.com");
  graph.insert_edge("ufl.edu", "samsung.com");
  graph.insert_edge("roblox.com", "instagram.com");
  graph.insert_edge("python.org", "getbootstrap.com");
  graph.insert_edge("zoom.us", "openai.com");
  graph.insert_edge("google.com", "aman.com");
  graph.insert_edge("roblox.com", "zoom.us");
  graph.insert_edge("openai.com", "microsoft.com");
  graph.insert_edge("chase.com", "mozilla.org");
  graph.insert_edge("facebook.com", "google.com");
  graph.insert_edge("weather.com", "pcbuildinguf.com");
  graph.insert_edge("github.com", "aman.com");
  graph.insert_edge("aman.com", "github.com");
  graph.insert_edge("zoom.us", "apple.com");
  graph.insert_edge("weather.com", "roblox.com");
  graph.insert_edge("ufl.edu", "zoom.us");
  graph.insert_edge("disney.com", "mozilla.org");
  graph.insert_edge("google.com", "reactjs.org");
  graph.insert_edge("mozilla.org", "chase.com");
  graph.insert_edge("getbootstrap.com", "youtube.com");
  graph.insert_edge("aman.com", "disney.com");
  graph.insert_edge("apple.com", "youtube.com");
  graph.insert_edge("stackoverflow.com", "instagram.com");
  graph.insert_edge("mozilla.org", "stackoverflow.com");
  graph.insert_edge("getbootstrap.com", "reactjs.org");
  graph.insert_edge("zoom.us", "ufl.edu");
  graph.insert_edge("apple.com", "chase.com");
  graph.insert_edge("youtube.com", "facebook.com");
  graph.insert_edge("roblox.com", "apple.com");
  graph.insert_edge("wikipedia.org", "microsoft.com");
  graph.insert_edge("ufl.edu", "mozilla.org");
  graph.insert_edge("apple.com", "google.com");
  graph.insert_edge("reactjs.org", "disney.com");
  graph.insert_edge("roblox.com", "openai.com");
  graph.insert_edge("reactjs.org", "aman.com");
  graph.insert_edge("chase.com", "instagram.com");
  graph.insert_edge("pcbuildinguf.com", "microsoft.com");
  graph.insert_edge("getbootstrap.com", "facebook.com");
  graph.insert_edge("ufl.edu", "openai.com");
  graph.insert_edge("stackoverflow.com", "apple.com");
  graph.insert_edge("wikipedia.org", "python.org");
  graph.insert_edge("microsoft.com", "apple.com");
  graph.insert_edge("instagram.com", "stackoverflow.com");
  graph.insert_edge("getbootstrap.com", "zoom.us");
  graph.insert_edge("mozilla.org", "ufl.edu");
  graph.insert_edge("instagram.com", "weather.com");
  graph.insert_edge("aman.com", "instagram.com");
  graph.insert_edge("stackoverflow.com", "zoom.us");
  graph.insert_edge("roblox.com", "youtube.com");
  graph.insert_edge("openai.com", "youtube.com");
  graph.insert_edge("mozilla.org", "youtube.com");
  graph.insert_edge("aman.com", "facebook.com");
  graph.insert_edge("python.org", "apple.com");
  graph.insert_edge("openai.com", "ufl.edu");
  graph.insert_edge("google.com", "disney.com");
  graph.insert_edge("weather.com", "ufl.edu");
  graph.insert_edge("github.com", "apple.com");
  graph.insert_edge("aman.com", "pcbuildinguf.com");
  graph.insert_edge("instagram.com", "mozilla.org");
  graph.insert_edge("stackoverflow.com", "mozilla.org");
  graph.insert_edge("wikipedia.org", "github.com");
  graph.insert_edge("aman.com", "stackoverflow.com");
  graph.insert_edge("chase.com", "roblox.com");
  graph.insert_edge("stackoverflow.com", "microsoft.com");
  graph.insert_edge("youtube.com", "google.com");
  graph.insert_edge("roblox.com", "wikipedia.org");
  graph.insert_edge("github.com", "google.com");
  graph.insert_edge("getbootstrap.com", "mozilla.org");
  graph.insert_edge("ufl.edu", "github.com");
  graph.insert_edge("google.com", "facebook.com");
  graph.insert_edge("ufl.edu", "apple.com");
  graph.insert_edge("youtube.com", "aman.com");
  graph.insert_edge("youtube.com", "roblox.com");
  graph.insert_edge("instagram.com", "disney.com");
  graph.insert_edge("facebook.com", "github.com");
  graph.insert_edge("aman.com", "openai.com");
  graph.insert_edge("getbootstrap.com", "stackoverflow.com");
  graph.insert_edge("zoom.us", "github.com");
  graph.insert_edge("facebook.com", "zoom.us");
  graph.insert_edge("zoom.us", "mozilla.org");
  graph.insert_edge("youtube.com", "instagram.com");
  graph.insert_edge("weather.com", "facebook.com");
  graph.insert_edge("youtube.com", "getbootstrap.com");
  graph.insert_edge("zoom.us", "samsung.com");
  graph.insert_edge("python.org", "chase.com");
  graph.insert_edge("samsung.com", "pcbuildinguf.com");
  graph.insert_edge("mozilla.org", "getbootstrap.com");
  graph.insert_edge("chase.com", "disney.com");
  graph.insert_edge("instagram.com", "zoom.us");
  graph.insert_edge("samsung.com", "roblox.com");
  graph.insert_edge("python.org", "github.com");
  graph.insert_edge("getbootstrap.com", "disney.com");
  graph.insert_edge("youtube.com", "pcbuildinguf.com");
  graph.insert_edge("roblox.com", "getbootstrap.com");
  graph.insert_edge("reactjs.org", "getbootstrap.com");
  graph.insert_edge("samsung.com", "aman.com");
  graph.insert_edge("samsung.com", "google.com");
  graph.insert_edge("google.com", "python.org");
  graph.insert_edge("samsung.com", "zoom.us");
  graph.insert_edge("chase.com", "python.org");
  graph.insert_edge("mozilla.org", "github.com");
  graph.insert_edge("apple.com", "instagram.com");
  graph.insert_edge("facebook.com", "samsung.com");
  graph.insert_edge("getbootstrap.com", "roblox.com");
  graph.insert_edge("ufl.edu", "wikipedia.org");
  graph.insert_edge("instagram.com", "aman.com");
  graph.insert_edge("github.com", "reactjs.org");
  graph.insert_edge("reactjs.org", "apple.com");
  graph.insert_edge("aman.com", "samsung.com");
  graph.insert_edge("github.com", "ufl.edu");
  graph.insert_edge("openai.com", "apple.com");
  graph.insert_edge("ufl.edu", "stackoverflow.com");
  graph.insert_edge("facebook.com", "roblox.com");
  graph.insert_edge("disney.com", "google.com");
  graph.insert_edge("google.com", "instagram.com");
  graph.insert_edge("samsung.com", "weather.com");
  graph.insert_edge("wikipedia.org", "samsung.com");
  graph.insert_edge("zoom.us", "reactjs.org");
  graph.insert_edge("reactjs.org", "roblox.com");
  graph.insert_edge("weather.com", "openai.com");
  graph.insert_edge("mozilla.org", "pcbuildinguf.com");
  graph.insert_edge("pcbuildinguf.com", "facebook.com");
  graph.simple_page_rank(12);

  string output = graph.get_page_rank_string();
  string req_output = R"(aman.com 0.05
apple.com 0.06
chase.com 0.05
disney.com 0.04
facebook.com 0.05
getbootstrap.com 0.05
github.com 0.06
google.com 0.06
instagram.com 0.07
microsoft.com 0.04
mozilla.org 0.05
openai.com 0.04
pcbuildinguf.com 0.03
python.org 0.03
reactjs.org 0.02
roblox.com 0.05
samsung.com 0.03
stackoverflow.com 0.04
ufl.edu 0.04
weather.com 0.03
wikipedia.org 0.02
youtube.com 0.04
zoom.us 0.05
)";

  REQUIRE(output == req_output);
}

TEST_CASE("Edges that go both directions", "[not_simple]") {
  AdjacencyList graph;
  graph.insert_edge("siteA.com", "siteB.com");
  graph.insert_edge("siteB.com", "siteA.com");
  graph.insert_edge("siteA.com", "siteC.com");
  graph.insert_edge("siteC.com", "siteB.com");
  graph.simple_page_rank(10);

  string output = graph.get_page_rank_string();
  string req_output = R"(siteA.com 0.40
siteB.com 0.41
siteC.com 0.20
)";

  REQUIRE(output == req_output);
}

TEST_CASE("Edges that go in a cycle", "[not_simple]") {
  AdjacencyList graph;
  graph.insert_edge("siteA.com", "siteB.com");
  graph.insert_edge("siteB.com", "siteC.com");
  graph.insert_edge("siteC.com", "siteD.com");
  graph.insert_edge("siteD.com", "siteA.com");
  graph.simple_page_rank(20);

  string output = graph.get_page_rank_string();
  string req_output = R"(siteA.com 0.25
siteB.com 0.25
siteC.com 0.25
siteD.com 0.25
)";

  REQUIRE(output == req_output);
}

TEST_CASE("Isolated edge sideD", "[not_simple]") {
  AdjacencyList graph;
  graph.insert_edge("siteA.com", "siteB.com");
  graph.insert_edge("siteB.com", "siteC.com");
  graph.insert_edge("siteC.com", "siteA.com");
  graph.insert_edge("siteC.com", "siteD.com");
  graph.simple_page_rank(5);

  string output = graph.get_page_rank_string();
  string req_output = R"(siteA.com 0.06
siteB.com 0.12
siteC.com 0.12
siteD.com 0.06
)"; // B and C are off by +0.01 on the website

  REQUIRE(output == req_output);
}

TEST_CASE("Graph with only indegrees", "[not_simple]") {
  AdjacencyList graph;
  graph.insert_edge("siteA.com", "siteB.com");
  graph.insert_edge("siteB.com", "siteC.com");
  graph.simple_page_rank(2);

  string output = graph.get_page_rank_string();
  string req_output = R"(siteA.com 0.00
siteB.com 0.33
siteC.com 0.33
)";

  REQUIRE(output == req_output);
}

TEST_CASE("Small graph with one of each degrees", "[not_simple]") {
  AdjacencyList graph;
  graph.insert_edge("siteA.com", "siteB.com");
  graph.insert_edge("siteC.com", "siteB.com");
  graph.simple_page_rank(2);

  string output = graph.get_page_rank_string();
  string req_output = R"(siteA.com 0.00
siteB.com 0.67
siteC.com 0.00
)";

  REQUIRE(output == req_output);
}

*/