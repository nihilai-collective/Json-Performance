
----
### Uint64 Test Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Uint64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Uint64%20Test%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3050.42 | 0.187647 | 771.768ms | 1213 | 320 | 162.045 | 379.228 | 0.228782 | 1.83045 | 8.05936 | 0.97197 | 0.000826979 | 7.9864e-05 | 1.80338e-05 | 1(Win) | true |
| simdjson (reflection) | 2964.46 | 0.138945 | 784.038ms | 1213 | 80 | 23.5184 | 390.225 | 0.192567 | 1.88472 | 8.70074 | 1.11789 | 0.000824402 | 8.24402e-05 | 0 | 2(Loss) | true |
| Glaze | 955.763 | 0.07587 | 864.303ms | 1213 | 1280 | 1079.37 | 1210.35 | 0.174683 | 5.46902 | 19.723 | 2.73207 | 0.00121535 | 0.000257626 | 0.000128813 | 3(Loss) | true |
