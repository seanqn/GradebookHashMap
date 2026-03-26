#ifndef GRADEBOOK_H
#define GRADEBOOK_H

#include <cmath>
#include <string>
#include <unordered_map>
#include <vector>

class Gradebook {
    public:
    virtual ~Gradebook() {
    }
    virtual double GetScore(std::string assignmentName, int studentID) = 0;
    virtual void SetScore(std::string assignmentName, int studentID,
      double score) = 0;
    virtual std::unordered_map<int, double> GetAssignmentScores(
      std::string assignmentName) = 0;
    virtual std::vector<std::string> GetSortedAssignmentNames() = 0;
    virtual std::vector<int> GetSortedStudentIDs() = 0;
    virtual std::unordered_map<std::string, double> GetStudentScores(
      int studentID) = 0;

};

#endif