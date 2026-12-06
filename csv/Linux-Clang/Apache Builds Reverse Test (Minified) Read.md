
----
### Apache Builds Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1134.67 | 0.0462654 | 8711.83ms | 94653 | 4890 | 6.62443e+06 | 79554.2 | 0.183545 | 4.46064 | 20.9291 | 4.24701 | 0.0103615 | 1.59489e-05 | 7.49914e-06 | 1(Win) | true |
| simdjson (ondemand) | 709.701 | 0.0190429 | 6880.62ms | 94653 | 2560 | 1.50184e+06 | 127192 | 0.0412378 | 7.12186 | 35.2003 | 7.04689 | 0.0145843 | 2.02013e-05 | 1.3495e-05 | 2(Loss) | true |
