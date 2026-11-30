
----
### CitmCatalog Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 19744 | 0.0606825 | 7765.09ms | 1439562 | 4890 | 8.70615e+06 | 69533.7 | 0.0548951 | 0.255581 | 0.696576 | 0.0779196 | 0.000487325 | 0.0183495 | 4.70562e-06 | 1(Win) | true |
| Glaze | 7901.74 | 0.0794403 | 9302.62ms | 1439584 | 2560 | 4.87697e+07 | 173746 | 0.077658 | 0.633458 | 3.11679 | 0.497885 | 0.000878556 | 0.0178785 | 1.30127e-05 | 2(Loss) | true |
| simdjson (reflection) | 552.745 | 0.535039 | 7721.61ms | 1439562 | 160 | 2.82554e+10 | 2.48374e+06 | 0.0076058 | 9.00947 | 35.564 | 6.42575 | 0.0161659 | 0.311793 | 0.00632014 | 3(Loss) | true |
