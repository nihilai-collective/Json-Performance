
----
### Canada Sparse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Sparse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Sparse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 10471.9 | 0.151069 | 6098.37ms | 5212421 | 30 | 1.54278e+07 | 474695 | 0.147871 | 0.482269 | 1.94446 | 0.198823 | 0.00229954 | 0.0394273 | 1.79187e-05 | 1(Win) | true |
| simdjson (ondemand) | 10037.8 | 0.0598062 | 6409.18ms | 5212421 | 640 | 5.61399e+07 | 495221 | 0.0642831 | 0.503211 | 2.19705 | 0.202784 | 0.00178246 | 0.0394755 | 2.90802e-06 | 2(Loss) | true |
