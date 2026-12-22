# s = [1,2,3,4,5,6,7,8,9]
# print(s)
#
# s.append(10)
# print(s)
#
# s.insert(2,80)
# print(s)
#
# e = s.pop(1)
# print(s)
#
# e = s.pop()
# print(s)

num_list1 = [19,23,54,64,875,20,109,232,123,54]
num_list2 = [55,80,72,35,60,123,54,29,91]

# for i in num_list2:
#     num = 0
#     if i in num_list1:# 如果元素i在num_list1中，存在返回True，不存在返回False
#     # if i not in num_list1 如果元素i不在num_list1中
#         num_list2.pop(num)
#     num += 1
# num_list1=num_list1 + num_list2
# # num_list1.append(num_list2) # 这种是把num_list2整个作为一个元素添加进去
# #第二种结果为[19, 23, 54, 64, 875, 20, 109, 232, 123, 54, [80, 72, 35, 60, 123, 54, 29, 91]]
# print(num_list1)

num_list = [*num_list1,*num_list2]
print(num_list)