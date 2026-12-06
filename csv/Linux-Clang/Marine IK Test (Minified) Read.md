
----
### Marine IK Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 813.904 | 0.178556 | 6701.96ms | 1834197 | 80 | 1.17811e+09 | 2.14918e+06 | 0.166116 | 3.04191 | 1(Win) | true |
| Jsonifier (two-stage) | 737.842 | 0.0716026 | 7361.03ms | 1834197 | 80 | 2.30522e+08 | 2.37073e+06 | 0.380131 | 3.3555 | 2(Loss) | true |
| Glaze | 666.129 | 0.129744 | 8228.71ms | 1834197 | 30 | 3.48237e+08 | 2.62596e+06 | 0.114499 | 3.71676 | 3(Loss) | true |
| simdjson (ondemand) | 618.259 | 0.101811 | 9040.01ms | 1834197 | 30 | 2.48922e+08 | 2.82928e+06 | 0.0947606 | 4.00454 | 4(Loss) | true |
