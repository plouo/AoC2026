import z3

file  = open("input.txt","r")
s = file.readline()
l=[]
while s:
    l.append(s)
    print(s)
    s=file.readline()

lf = []
for st in l:
    st = st.replace("\n","")
    st = st.replace(","," ")
    lt= st.split(" ")
    print(lt)
    if lt[2][0] == 'b':
        lf.append(['b',lt[0],lt[3],lt[5]])
    elif lt[2][0] == '+'or lt[2][0] == '-':
        lf.append(['f',lt[0],lt[5],(int(lt[2]),int(lt[3]))])
    else :
        lf.append(['a',lt[0],(int(lt[3]),int(lt[4]))])

print(lf)


s1 = z3.Solver()
s2 = z3.Solver()
for lst in lf:
    if lst[0] == 'b':
        x = z3.Int(lst[1])
        y = z3.Int(lst[2])
        z = z3.Int(lst[3])
        s1.add(2*x-y-z == 0)
        s2.add(2*x-y-z == 0)

    elif lst[0] == 'f':
        x = z3.Int(lst[1])
        y = z3.Int(lst[2])
        vx,vy = lst[3]
        s1.add(x-y == vx)
        s2.add(x-y == vy)
    else :
        x = z3.Int(lst[1])
        vx,vy = lst[2]
        s1.add(x == vx)
        s2.add(x == vy)

s1.check()
s2.check()
model1 = s1.model()
model2 = s2.model()
