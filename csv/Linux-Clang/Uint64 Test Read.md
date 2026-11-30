
----
### Uint64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Uint64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 1829.88 | 0.0783544 | 770.098ms | 1213 | 320 | 78.5147 | 632.175 | 0.0711322 | 2.99286 | 11.1674 | 2.70074 | 0.00147104 | 5.92539e-05 | 2.57626e-06 | 1(Win) | true |
| simdjson (stage-1) | 971.908 | 0.056837 | 825.649ms | 1213 | 320 | 146.448 | 1190.24 | 0.0409748 | 5.47441 | 24.676 | 5.50206 | 0.00142982 | 9.27453e-05 | 2.57626e-06 | 2(Loss) | true |
