
----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1259.62 | 0.135141 | 1049.83ms | 4390 | 40 | 807.025 | 3323.72 | 0.0243142 | 4.06405 | 18.1157 | 3.37198 | 0.00220957 | 6.83371e-05 | 2.2779e-05 | 1(Win) | true |
| simdjson (ondemand) | 1074.1 | 0.0593003 | 1108.62ms | 4390 | 2560 | 13677 | 3897.79 | 0.121892 | 4.80838 | 20.2009 | 3.49795 | 0.00249199 | 3.2389e-05 | 7.38539e-06 | 2(Loss) | true |
