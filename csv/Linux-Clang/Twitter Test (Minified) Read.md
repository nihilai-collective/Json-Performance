
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1965.77 | 0.190292 | 5991.3ms | 466906 | 320 | 5.94547e+07 | 226515 | 0.0214049 | 2.56165 | 7.17524 | 1.3693 | 0.0108946 | 0.01641 | 6.03307e-05 | 1(Win) | true |
| Glaze | 1838.26 | 0.0848186 | 6401.12ms | 466906 | 1280 | 5.40306e+07 | 242228 | 0.183132 | 2.73932 | 10.0587 | 1.80154 | 0.0128194 | 0.0142171 | 6.92357e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1550.34 | 0.103214 | 7531.62ms | 466906 | 1280 | 1.12484e+08 | 287211 | 0.0572083 | 3.23615 | 9.63702 | 1.56891 | 0.0205105 | 0.0307935 | 0.000170133 | 3(Loss) | true |
| simdjson (ondemand) | 920.074 | 0.208716 | 6266.68ms | 466906 | 160 | 1.63247e+08 | 483957 | 0.0653092 | 5.44828 | 18.6908 | 3.16588 | 0.0138591 | 0.0413309 | 0.000862647 | 4(Loss) | true |
