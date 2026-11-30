
----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1604.03 | 0.167785 | 1011.67ms | 4857 | 320 | 7512.15 | 2887.72 | 0.00303017 | 3.25381 | 12.8423 | 2.47972 | 0.00072447 | 3.60305e-05 | 1.9302e-06 | 1(Win) | true |
| simdjson (ondemand) | 1419.47 | 0.0503331 | 1049.52ms | 4857 | 1280 | 3453.06 | 3263.19 | 0.121163 | 3.67367 | 14.3613 | 2.56187 | 0.000320736 | 0.000133827 | 7.39911e-05 | 2(Loss) | true |
