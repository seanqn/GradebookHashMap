## GradebookHashMap
Gradebook intends for derived classes to implement an unordered_map for efficient storage and data manipulation. Derived class CourseGradebook
implements an unordered_map where a student's unique ID is the key, and a nested unordered_map with <key, value>(assignment, grade) pairs as the outer maps value.
C++ maps adopt a hash map data structure, so any Gradebook has access to average O(1) complexity methods that automatically handle collisions via seperate
chaining.
