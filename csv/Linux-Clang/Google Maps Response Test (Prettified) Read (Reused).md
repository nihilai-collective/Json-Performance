
----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2580.48 | 0.0304127 | 1715.82ms | 25388 | 2560 | 20845.2 | 9382.7 | 0.0714549 | 1.98737 | 8.94269 | 1.52639 | 0.0029654 | 1.06473e-05 | 3.15417e-06 | 1(Win) | true |
| simdjson (ondemand) | 2213.94 | 0.0260809 | 1865.8ms | 25388 | 4890 | 39781.3 | 10936.1 | 0.144421 | 2.30688 | 9.61888 | 1.56688 | 0.00385619 | 1.30893e-05 | 3.74555e-06 | 2(Loss) | true |
