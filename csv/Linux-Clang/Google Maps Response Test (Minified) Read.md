
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 10384.7 | 0.0672309 | 820.313ms | 11812 | 640 | 340.389 | 1084.75 | 0.138808 | 0.513992 | 2.58813 | 0.1915 | 0.000125005 | 9.25965e-06 | 2.7779e-06 | 1(Win) | true |
| simdjson (stage-1) | 9508.15 | 0.0168156 | 828.934ms | 11812 | 640 | 25.4014 | 1184.75 | 0.0135822 | 0.560365 | 2.59042 | 0.11683 | 8.46597e-05 | 3.83614e-06 | 2.64561e-07 | 2(Loss) | true |
