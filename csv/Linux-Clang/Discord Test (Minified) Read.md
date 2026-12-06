
----
### Discord Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 10920.4 | 0.0447634 | 1205.4ms | 56369 | 2560 | 12430.4 | 4922.66 | 0.116617 | 0.477756 | 2.35159 | 0.170856 | 3.70882e-05 | 2.39078e-06 | 1.80174e-07 | 1(Win) | true |
| simdjson (stage-1) | 10602.5 | 0.0717168 | 1221.7ms | 56369 | 320 | 4231.14 | 5070.29 | 0.011835 | 0.498545 | 2.3721 | 0.103674 | 5.36088e-05 | 1.60771e-06 | 0 | 2(Loss) | true |
