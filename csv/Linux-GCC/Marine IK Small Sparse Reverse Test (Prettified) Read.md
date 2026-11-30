
----
### Marine IK Small Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7719.99 | 0.0748687 | 939.725ms | 18245 | 2560 | 7289.44 | 2253.86 | 0.16512 | 0.678807 | 3.17013 | 0.468951 | 0.000323034 | 8.13579e-06 | 7.06529e-07 | 1(Win) | true |
| simdjson (ondemand) | 6549.66 | 0.0260881 | 987.859ms | 18245 | 4890 | 2348.78 | 2656.59 | 0.242854 | 0.794184 | 4.40005 | 0.637161 | 0.00024986 | 8.08132e-06 | 7.84595e-07 | 2(Loss) | true |
