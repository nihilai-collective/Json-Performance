
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2058.63 | 0.594158 | 568.782ms | 11812 | 160 | 169128 | 5471.99 | 0.411616 | 1.19707 | 1(Win) | true |
| Jsonifier (two-stage) | 1834.43 | 0.142642 | 627.423ms | 11812 | 30 | 2301.77 | 6140.77 | 0.561364 | 1.34372 | 2(Loss) | true |
| Glaze | 1682.56 | 0.16965 | 679.704ms | 11812 | 2560 | 330259 | 6695.04 | 0.129683 | 1.46583 | 3(Loss) | true |
| simdjson (ondemand) | 1003.71 | 0.112692 | 1175.1ms | 11812 | 40 | 6398.49 | 11223.1 | 0.754157 | 2.46077 | 4(Loss) | true |
