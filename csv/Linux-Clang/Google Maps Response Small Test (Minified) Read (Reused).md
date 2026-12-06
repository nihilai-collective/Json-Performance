
----
### Google Maps Response Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1407.99 | 0.0417539 | 1039.1ms | 4390 | 4890 | 7537.66 | 2973.49 | 0.111838 | 3.7008 | 16.8991 | 3.03759 | 0.00239026 | 4.20644e-05 | 6.42844e-06 | 1(Win) | true |
| simdjson (ondemand) | 1156.4 | 0.0859009 | 1097.57ms | 4390 | 640 | 6189.95 | 3620.39 | 0.0695228 | 4.50238 | 18.7957 | 3.1754 | 0.00377776 | 2.88297e-05 | 7.11845e-07 | 2(Loss) | true |
