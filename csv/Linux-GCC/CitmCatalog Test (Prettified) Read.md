
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 14988.1 | 0.154665 | 8103.7ms | 1151920 | 30 | 385527 | 73295 | 0.0236886 | 0.339914 | 1.80099 | 0.0980693 | 0.000240063 | 0.00380411 | 6.91599e-06 | 1(Win) | true |
| simdjson (stage-1) | 14014.5 | 0.0207252 | 8608.32ms | 1151920 | 2560 | 675659 | 78387.1 | 0.166057 | 0.363248 | 1.9361 | 0.073131 | 0.000325542 | 0.00675223 | 1.40187e-06 | 2(Loss) | true |
