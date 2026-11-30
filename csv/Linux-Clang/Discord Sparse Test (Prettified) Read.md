
----
### Discord Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3180.38 | 0.0340235 | 3256.03ms | 83958 | 2560 | 187830 | 25175.8 | 0.191046 | 1.59388 | 7.18874 | 1.21346 | 0.00220555 | 2.14532e-05 | 1.21666e-05 | 1(Win) | true |
| simdjson (ondemand) | 3035.5 | 0.0746801 | 3366.74ms | 83958 | 640 | 248344 | 26377.4 | 0.0811306 | 1.6672 | 7.42205 | 1.16181 | 0.00281629 | 3.51924e-05 | 2.26862e-05 | 2(Loss) | true |
