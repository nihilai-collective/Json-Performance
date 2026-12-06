
----
### Marine IK Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Marine%20IK%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 3121.37 | 0.0563788 | 646.805ms | 18245 | 80 | 790.169 | 5574.41 | 0.0724817 | 0.789242 | 1(Win) | true |
| Jsonifier | 2832.3 | 0.120456 | 700.691ms | 18245 | 4890 | 267778 | 6143.35 | 0.0421242 | 0.870294 | 2(Loss) | true |
| simdjson (reflection) | 2530.42 | 0.314537 | 764.823ms | 18245 | 640 | 299383 | 6876.24 | 0.00940828 | 0.974527 | 3(Loss) | true |
| Glaze | 1991.86 | 0.048782 | 948.372ms | 18245 | 40 | 726.356 | 8735.45 | 0.164004 | 1.23901 | 4(Loss) | true |
| simdjson (ondemand) | 1899.7 | 0.0892333 | 1011.01ms | 18245 | 4890 | 326648 | 9159.21 | 0.0315984 | 1.2994 | 5(Loss) | true |
