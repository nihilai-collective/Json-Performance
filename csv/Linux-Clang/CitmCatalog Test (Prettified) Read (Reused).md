
----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2895.28 | 0.0624088 | 5362.5ms | 1151920 | 320 | 1.79435e+07 | 379431 | 0.0344765 | 1.74258 | 7.99772 | 1.3081 | 0.005808 | 0.031559 | 2.06449e-05 | 1(Win) | true |
| simdjson (ondemand) | 2655.97 | 0.096046 | 5786.65ms | 1151920 | 80 | 1.26255e+07 | 413618 | 0.0450014 | 1.90098 | 8.28761 | 1.21759 | 0.00697298 | 0.0340386 | 1.44541e-05 | 2(Loss) | true |
