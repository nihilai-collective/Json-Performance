
----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2638.02 | 0.152097 | 69.0671ms | 1691 | 320 | 276.643 | 611.316 | 0.00868952 | 0.892449 | 1(Win) | true |
| Glaze | 2276.81 | 0.0972843 | 79.4349ms | 1691 | 80 | 37.9848 | 708.3 | 0.0775905 | 1.0451 | 2(Loss) | true |
| Jsonifier (two-stage) | 1985.03 | 0.141411 | 90.206ms | 1691 | 160 | 211.175 | 812.413 | 0.0722632 | 1.20472 | 3(Loss) | true |
| simdjson (reflection) | 1924.82 | 0.407933 | 91.83ms | 1691 | 4890 | 57121 | 837.827 | 0.0505726 | 1.24378 | 4(Loss) | true |
| simdjson (ondemand) | 1442.24 | 0.313291 | 120.121ms | 1691 | 4890 | 60009.3 | 1118.17 | 0.115318 | 1.67434 | 5(Loss) | true |
