
----
### Marine IK Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 10192.3 | 0.0738755 | 959.214ms | 24893 | 4890 | 14478.4 | 2329.19 | 0.236741 | 0.515073 | 1.5052 | 0.215683 | 7.01407e-05 | 2.17454e-05 | 8.41228e-06 | 1(Win) | true |
| Glaze | 3539.28 | 0.139945 | 1395ms | 24579 | 1280 | 109958 | 6622.92 | 0.155491 | 1.46227 | 3.91814 | 0.477684 | 0.000352721 | 1.84672e-05 | 4.67243e-06 | 2(Loss) | true |
| simdjson (reflection) | 552.703 | 0.155712 | 5020.95ms | 24893 | 2560 | 1.14512e+07 | 42952.2 | 0.00400775 | 9.22319 | 35.5749 | 5.7104 | 0.00765324 | 0.000163606 | 9.67893e-05 | 3(Loss) | true |
