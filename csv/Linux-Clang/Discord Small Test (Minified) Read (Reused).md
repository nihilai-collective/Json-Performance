
----
### Discord Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3025.22 | 0.167226 | 914.717ms | 4857 | 4890 | 32058.1 | 1531.13 | 0.146253 | 1.71685 | 6.7134 | 1.26848 | 0.000764229 | 8.31553e-05 | 3.30516e-05 | 1(Win) | true |
| Glaze | 2409.55 | 0.124764 | 954.533ms | 4857 | 4890 | 28129 | 1922.35 | 0.239307 | 2.14331 | 9.30966 | 1.68973 | 0.00120102 | 5.98297e-05 | 1.77258e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2053.32 | 0.208562 | 989.908ms | 4857 | 2560 | 56667.6 | 2255.86 | 0.0455031 | 2.50434 | 10.5746 | 1.65761 | 0.000793635 | 7.05329e-05 | 2.47709e-05 | 3(Loss) | true |
| simdjson (ondemand) | 890.696 | 0.0904044 | 1287.06ms | 4857 | 4890 | 108085 | 5200.42 | 0.0176257 | 5.66888 | 21.0669 | 3.38625 | 0.00298206 | 6.70716e-05 | 2.08415e-05 | 4(Loss) | true |
