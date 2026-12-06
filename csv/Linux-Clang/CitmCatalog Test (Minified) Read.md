
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 10174.8 | 0.0368547 | 5440.82ms | 500299 | 4890 | 1.4605e+06 | 46892.4 | 0.0189959 | 0.505479 | 2.57397 | 0.189557 | 3.00025e-05 | 5.36285e-06 | 3.58518e-06 | 1(Win) | true |
| simdjson (stage-1) | 9572.01 | 0.0108855 | 5715.19ms | 500299 | 2560 | 75368.4 | 49845.6 | 0.0415783 | 0.538132 | 2.57783 | 0.112559 | 1.03805e-05 | 2.9701e-06 | 1.61934e-06 | 2(Loss) | true |
