
----
### Instruments Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| simdjson (ondemand) | 2323.97 | 0.0418513 | 1050.33ms | 7932 | 4890 | 9074.7 | 3255.02 | 0.0900114 | 2.22314 | 10.1118 | 1.45562 | 0.000479949 | 3.41605e-05 | 1.44634e-05 | 1(Win) | true |
| Jsonifier (generic) | 2259.37 | 0.147045 | 1054.77ms | 7932 | 40 | 969.507 | 3348.07 | 0.0524902 | 2.30742 | 9.36195 | 1.70562 | 0.00128908 | 5.67322e-05 | 2.83661e-05 | 2(Loss) | true |
