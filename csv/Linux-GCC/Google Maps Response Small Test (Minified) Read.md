
----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1424.43 | 0.0259998 | 1015.2ms | 4390 | 4890 | 2855.58 | 2939.16 | 0.00611851 | 3.66464 | 16.733 | 3.16743 | 0.000838213 | 8.2871e-05 | 4.29494e-05 | 1(Win) | true |
| simdjson (ondemand) | 1137.75 | 0.0410239 | 1092.07ms | 4390 | 1280 | 2916.91 | 3679.76 | 0.0221913 | 4.57533 | 19.2114 | 3.57244 | 0.00167426 | 3.70159e-05 | 9.96583e-06 | 2(Loss) | true |
