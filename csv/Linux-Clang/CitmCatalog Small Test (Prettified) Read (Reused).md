
----
### CitmCatalog Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2136.01 | 0.188265 | 1004.76ms | 5839 | 30 | 722.654 | 2606.97 | 0.0127879 | 2.40522 | 9.64789 | 1.6233 | 0.00102186 | 2.2835e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 2126.51 | 0.0724138 | 1011.35ms | 5839 | 320 | 1150.62 | 2618.61 | 0.0157502 | 2.46242 | 9.93295 | 1.54085 | 0.00126038 | 1.9267e-05 | 4.28156e-06 | 2(Loss) | true |
