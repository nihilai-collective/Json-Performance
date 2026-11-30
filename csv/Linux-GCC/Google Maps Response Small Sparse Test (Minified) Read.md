
----
### Google Maps Response Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2605.34 | 0.0423014 | 872.477ms | 4390 | 2560 | 1182.9 | 1606.94 | 0.0524369 | 2.02544 | 9.3 | 1.65285 | 0.000746548 | 3.30118e-05 | 2.49146e-06 | 1(Win) | true |
| simdjson (ondemand) | 2079.13 | 0.0688232 | 934.205ms | 4390 | 80 | 153.648 | 2013.65 | 0.152941 | 2.52656 | 11.3041 | 1.90137 | 0.00117312 | 1.42369e-05 | 2.84738e-06 | 2(Loss) | true |
