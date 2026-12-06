
----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1532.65 | 0.204155 | 6938.15ms | 7351818 | 40 | 3.48886e+09 | 4.57457e+06 | 0.0697214 | 3.3123 | 14.3694 | 2.9311 | 0.0113722 | 0.184914 | 0.00162297 | 1(Win) | true |
| simdjson (ondemand) DID NOT CONVERGE | 938.062 | 0.293806 | 5262.78ms | 7351818 | 40 | 1.92889e+10 | 7.47418e+06 | 4.4453 | 5.44085 | 25.2886 | 5.06066 | 0.010879 | 0.437033 | 0.00879162 | -(Loss) | false |
