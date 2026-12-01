set BASE_URL="https://github.com/pvvx/ZigbeeTLc/raw/refs/heads/master/bin"
echo [] > index.json
for %%a in (../bin/1141-02??-0???3001-*.zigbee) do (
start /wait node scripts/add.js ../bin/%%a %BASE_URL%
)
copy /Y index.json ..\bin\index%1.json

echo [] > index.json
for %%a in (../bin/1286-0202-10993607-*.zigbee) do (
start /wait node scripts/add.js ../bin/%%a %BASE_URL%
)
copy /Y index.json ..\bin\th03_sonoff2z.json

echo [] > index.json
for %%a in (../bin/1286-0203-10983001-*.zigbee) do (
start /wait node scripts/add.js ../bin/%%a %BASE_URL%
)
copy /Y index.json ..\bin\zg227z_sonoff2z.json

echo [] > index.json
for %%a in (../bin/1141-d3a3-01993001-LKTMZL02*.zigbee) do (
start /wait node scripts/add.js ../bin/%%a %BASE_URL%
)
copy /Y index.json ..\bin\lktml02_tuya2z.json

echo [] > index.json
for %%a in (../bin/1141-d3a3-01983001-TS0201*.zigbee) do (
start /wait node scripts/add.js ../bin/%%a %BASE_URL%
)
copy /Y index.json ..\bin\ts0201_tuya2z.json

echo [] > index.json
for %%a in (../bin/1141-d3a3-01993001-TH01*.zigbee) do (
start /wait node scripts/add.js ../bin/%%a %BASE_URL%
)
copy /Y index.json ..\bin\th01_tuya2z.json

echo [] > index.json
for %%a in (../bin/1141-d3a3-01993001-TH02*.zigbee) do (
start /wait node scripts/add.js ../bin/%%a %BASE_URL%
)
copy /Y index.json ..\bin\th02_tuya2z.json

echo [] > index.json
for %%a in (../bin/1141-d3a3-01993001-TH03*.zigbee) do (
start /wait node scripts/add.js ../bin/%%a %BASE_URL%
)
copy /Y index.json ..\bin\th03_tuya2z.json

echo [] > index.json
for %%a in (../bin/1002-????-66993001-ZYZTH02*.zigbee) do (
start /wait node scripts/add.js ../bin/%%a %BASE_URL%
)
copy /Y index.json ..\bin\zyzth02_tuya2z.json

echo [] > index.json
for %%a in (../bin/1002-d3a3-66993001-ZYZTH03pz_*.zigbee) do (
start /wait node scripts/add.js ../bin/%%a %BASE_URL%
)
copy /Y index.json ..\bin\zyzth03p_tuya2z.json

echo [] > index.json
for %%a in (../bin/1141-d3a3-88993001-TS202PIR1*.zigbee) do (
start /wait node scripts/add.js ../bin/%%a %BASE_URL%
)
copy /Y index.json ..\bin\ts202pir1_tuya2z.json

echo [] > index.json
for %%a in (../bin/1286-0203-20973001-*.zigbee) do (
start /wait node scripts/add.js ../bin/%%a %BASE_URL%
)
copy /Y index.json ..\bin\zg303z_sonoff2z.json

echo [] > index.json
for %%a in (../bin/1286-0202-10933607-ZBTH01*.zigbee) do (
start /wait node scripts/add.js ../bin/%%a %BASE_URL%
)
copy /Y index.json ..\bin\zbeaconth01_tuya2z.json

echo [] > index.json
for %%a in (../bin/1286-0202-10933607-ZB2TH01*.zigbee) do (
start /wait node scripts/add.js ../bin/%%a %BASE_URL%
)
copy /Y index.json ..\bin\zbeacon2th01_tuya2z.json

echo [] > index.json
for %%a in (../bin/1141-0203-10923001-ZTY0201*.zigbee) do (
start /wait node scripts/add.js ../bin/%%a %BASE_URL%
)
copy /Y index.json ..\bin\zty0201_tuya2z.json


del *.zigbee
del index.json

@exit
