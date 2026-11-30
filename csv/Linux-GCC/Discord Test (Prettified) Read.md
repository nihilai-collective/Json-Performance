
----
### Discord Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 13429 | 0.0751029 | 1313.87ms | 83958 | 640 | 12833.1 | 5962.36 | 0.0256754 | 0.385099 | 2.04176 | 0.117452 | 5.70039e-05 | 5.4901e-06 | 3.10795e-06 | 1(Win) | true |
| simdjson (stage-1) | 12933.7 | 0.0584647 | 1336.99ms | 83958 | 1280 | 16767.9 | 6190.71 | 0.0798077 | 0.399856 | 2.18387 | 0.0844485 | 3.89611e-05 | 2.27979e-06 | 2.79157e-07 | 2(Loss) | true |
