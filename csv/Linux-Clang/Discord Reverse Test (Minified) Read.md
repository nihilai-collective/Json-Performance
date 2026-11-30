
----
### Discord Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 697.949 | 0.0427593 | 8428.05ms | 56369 | 4890 | 5.304e+06 | 77022.4 | 0.0331649 | 7.2339 | 33.7428 | 7.18161 | 0.0138881 | 9.27499e-05 | 5.27527e-05 | 1(Win) | true |
| simdjson (ondemand) | 210.863 | 0.107059 | 6704.21ms | 56369 | 80 | 5.95958e+06 | 254941 | 0.068661 | 23.9985 | 139.823 | 28.0837 | 0.0346631 | 0.000617582 | 0.000460359 | 2(Loss) | true |
