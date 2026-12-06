
----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1653.72 | 0.141311 | 992.291ms | 4669 | 80 | 1158.15 | 2692.54 | 0.000464248 | 3.1044 | 12.2215 | 2.43521 | 0.00170004 | 7.22853e-05 | 3.74813e-05 | 1(Win) | true |
| simdjson (ondemand) | 1579.68 | 0.131957 | 1009.87ms | 4669 | 640 | 8854.37 | 2818.74 | 0.00715132 | 3.29496 | 14.2786 | 2.2628 | 0.000723522 | 5.72259e-05 | 3.41347e-05 | 2(Loss) | true |
