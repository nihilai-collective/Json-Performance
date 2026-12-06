
----
### Google Maps Response Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1525.24 | 0.0372057 | 1518.2ms | 11812 | 1280 | 9664.92 | 7385.58 | 0.0589968 | 3.39495 | 16.5606 | 2.99983 | 0.003762 | 5.27139e-05 | 3.08214e-05 | 1(Win) | true |
| simdjson (ondemand) | 1201.65 | 0.0277068 | 1707.09ms | 11812 | 4890 | 32989.7 | 9374.48 | 0.0267315 | 4.27126 | 18.1335 | 3.37166 | 0.00615135 | 2.73369e-05 | 7.7042e-06 | 2(Loss) | true |
