
----
### Discord Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12709.6 | 0.0628372 | 1172.97ms | 56369 | 4890 | 34542.8 | 4229.68 | 0.35008 | 0.395268 | 1.47617 | 0.209885 | 0.000221844 | 1.51899e-05 | 6.38504e-06 | 1(Win) | true |
| Glaze | 4865.66 | 0.0736751 | 1851.98ms | 56369 | 4890 | 324001 | 11048.4 | 0.32536 | 1.02956 | 3.48653 | 0.483866 | 0.000120006 | 1.76713e-05 | 7.2521e-06 | 2(Loss) | true |
