
----
### Google Maps Response Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1257.34 | 0.110847 | 1054.47ms | 4390 | 160 | 2179.68 | 3329.76 | 0.0663025 | 4.14759 | 18.4077 | 3.36902 | 0.00257688 | 3.84396e-05 | 9.96583e-06 | 1(Win) | true |
| simdjson (ondemand) | 1061.08 | 0.0800344 | 1114.58ms | 4390 | 1280 | 12764.3 | 3945.64 | 0.184554 | 4.92781 | 20.2089 | 3.49203 | 0.00374092 | 9.48534e-05 | 5.08969e-05 | 2(Loss) | true |
