
----
### Discord Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2427.48 | 0.196666 | 266.532ms | 6701 | 4890 | 131081 | 2632.6 | 0.0698791 | 1.00874 | 1(Win) | true |
| Jsonifier (two-stage) | 2165.43 | 0.373066 | 301.381ms | 6701 | 40 | 4848.66 | 2951.18 | 0.0466133 | 1.13219 | 2(Loss) | true |
| Glaze | 1755.46 | 0.09845 | 372.181ms | 6701 | 80 | 1027.58 | 3640.39 | 0.298866 | 1.39933 | 3(Loss) | true |
| simdjson (ondemand) | 1022.57 | 0.0989773 | 628.346ms | 6701 | 30 | 1147.84 | 6249.5 | 0.402176 | 2.40975 | 4(Loss) | true |
