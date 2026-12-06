
----
### Github Events Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| simdjson (reflection) | 2374.74 | 0.536762 | 90.35ms | 2158 | 320 | 6924.44 | 866.634 | 0.288001 | 1.01016 | 1(Win) | true |
| Jsonifier | 2124.09 | 0.344941 | 109.688ms | 2158 | 4890 | 54620.3 | 968.897 | 0.736572 | 1.13301 | 2(Loss) | true |
| Glaze | 2105.81 | 0.239039 | 101.106ms | 2158 | 4890 | 26687.9 | 977.311 | 0.202702 | 1.14193 | 3(Loss) | true |
| Jsonifier (two-stage) | 2075.7 | 0.159673 | 102.327ms | 2158 | 80 | 200.506 | 991.487 | 0.00126075 | 1.16064 | 4(Loss) | true |
| simdjson (ondemand) | 1583.01 | 0.14822 | 135.303ms | 2158 | 80 | 297.058 | 1300.08 | 0.300997 | 1.531 | 5(Loss) | true |
