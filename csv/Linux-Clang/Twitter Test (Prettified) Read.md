
----
### Twitter Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2482.61 | 0.135253 | 6385.86ms | 631514 | 1280 | 1.37802e+08 | 242591 | 0.126394 | 2.01638 | 6.13865 | 1.14496 | 0.00846648 | 0.0199383 | 0.000390287 | 1(Win) | true |
| Glaze STATISTICAL TIE | 2020.92 | 0.145068 | 7864.66ms | 631514 | 160 | 2.99044e+07 | 298013 | 0.00361785 | 2.49754 | 9.08613 | 1.66303 | 0.0106894 | 0.0152984 | 0.00012277 | 2(Tie) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 2014.71 | 0.0989061 | 7882.97ms | 631514 | 1280 | 1.11891e+08 | 298931 | 0.0322408 | 2.4986 | 7.6225 | 1.19053 | 0.0163601 | 0.0349132 | 0.000142731 | 2(Tie) | true |
| simdjson (ondemand) | 1220.75 | 0.189213 | 6405.98ms | 631514 | 160 | 1.39423e+08 | 493350 | 0.185705 | 4.09851 | 14.1548 | 2.35676 | 0.0103974 | 0.0428677 | 0.000189376 | 4(Loss) | true |
