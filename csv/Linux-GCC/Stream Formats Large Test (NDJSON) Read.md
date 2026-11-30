
----
### Stream Formats Large Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Stream%20Formats%20Large%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Stream%20Formats%20Large%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Stream%20Formats%20Large%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 20409.4 | 0.0833788 | 9810.06ms | 16197086 | 640 | 2.54861e+08 | 756844 | 0.107248 | 0.247823 | 1.24513 | 0.0695898 | 6.23806e-05 | 0.0157028 | 0.000151453 | 1(Win) | true |
| simdjson (ondemand) | 17887.2 | 0.165443 | 5518.34ms | 16197086 | 320 | 6.53184e+08 | 863566 | 0.049593 | 0.281977 | 1.33577 | 0.0730531 | 8.01334e-05 | 0.0157219 | 0.000218821 | 2(Loss) | true |
