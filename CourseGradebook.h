#ifndef COURSEGRADEBOOK_H
#define COURSEGRADEBOOK_H

#include <algorithm>
#include "Gradebook.h"

class CourseGradebook : public Gradebook {
protected:
//    std::string m_assignmentName;
//    int m_studentID;
//    double m_assignmentScore;

// full gradebook maps a nested map to key (student ID)
// nested map maps an assignment score to an assignment name key
   std::unordered_map<int, std::unordered_map<std::string, double> > gradebookMap;

public:
   virtual ~CourseGradebook() {
   }

    // gets assignment score value from all student ID's which <unordered_map> value contains assignmentName
    // the scores are returned as a map, tmpMap
   std::unordered_map<int, double> GetAssignmentScores(std::string assignmentName) override {
      std::unordered_map<int, double> tmpMap;

        for (auto [id, assignmentMap] : gradebookMap) {
            for (auto [assignment, grade] : assignmentMap) {
                if (assignment == assignmentName && grade != NAN) {
                    tmpMap.insert(std::pair<int, double>(id, grade));
                    break;
                }
            }
        }

      return tmpMap;
   }

   double GetScore(std::string assignmentName, int studentID) override {
      auto idIterator = gradebookMap.find(studentID);
      if (idIterator != gradebookMap.end()) {
        auto assignmentIterator = idIterator->second.find(assignmentName);
        if (assignmentIterator != idIterator->second.end()) {
            return assignmentIterator->second;
        }
      }

      return NAN;
   }
   
   // if any and all id keys are not ensured to have all unique assignments in their assignmentMap, all assignments must be traversed 
   std::vector<std::string> GetSortedAssignmentNames() override {
      std::vector<std::string> tmpVector;

      // the seen map stores assignments before inserted into vector
      // seen performs checks so only unique assignments are inserted into the vector
      // bool value mocks data, value data type is arbitrary
      std::unordered_map<std::string, bool> seen;

      for (auto [id, assignmentMap] : gradebookMap) {
        for (auto [assignment, grade] : assignmentMap) {
          auto uniqueAssignment = seen.insert({assignment, true});
            if (uniqueAssignment.second) {
              tmpVector.push_back(assignment);
            }
        }
      }

      std::sort(tmpVector.begin(), tmpVector.end());

      return tmpVector;
   }
   
   // GetSortedStudentIDs() returns a vector with all distinct student IDs,
   // sorted in ascending order.
   std::vector<int> GetSortedStudentIDs() override {
      std::vector<int> tmpVector;
      
      for (auto [id, assignmentMap] : gradebookMap) {
        tmpVector.push_back(id);
      }

      std::sort(tmpVector.begin(), tmpVector.end());

      return tmpVector;
   }
   
   // GetStudentScores() gets all scores that exist in the gradebook for the
   // student whose ID equals the studentID parameter. Scores are returned as
   // an unordered_map that maps an assignment name to the student's
   // corresponding score for that assignment.
   std::unordered_map<std::string, double> GetStudentScores(int studentID) override {
      std::unordered_map<std::string, double> tmpMap;
      for (auto [id, assignmentMap] : gradebookMap) {
        if (id == studentID) {
            for (auto [assignment, grade] : assignmentMap) {
                tmpMap.insert(std::pair<std::string, double>(assignment, grade));
            }
        }
      }
      return tmpMap;
   }

   void SetScore(std::string assignmentName, int studentID, double score) override {
      gradebookMap[studentID][assignmentName] = score;
   }
};

#endif