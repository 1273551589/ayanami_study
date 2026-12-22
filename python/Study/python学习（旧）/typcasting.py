name = "Bro Code"
age = 25
gpa = 3.2
is_student = True

print(type(name))
print(type(age))
print(type(gpa))

gpa = int(gpa)
print(gpa)
print(type(gpa))

age = float(age)
print(age)

age = str(age)
age += "1"
print(age)
print(type(age))

print(name)
name = ""
name = bool(name)
print(name)