
----
### Discord Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1075.17 | 0.129282 | 1344.18ms | 6701 | 160 | 9447.56 | 5943.77 | 0.0236648 | 4.82101 | 20.7124 | 4.05969 | 0.00502537 | 3.26444e-05 | 2.79809e-06 | 1(Win) | true |
| simdjson (ondemand) | 312.904 | 0.0212341 | 2791.6ms | 6701 | 4890 | 91967.5 | 20423.4 | 0.0196805 | 16.3231 | 76.3394 | 15.9661 | 0.0364045 | 6.01503e-05 | 2.29798e-05 | 2(Loss) | true |
