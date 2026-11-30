
----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2497.87 | 0.218516 | 2537.46ms | 53331 | 4890 | 9.68044e+06 | 20361.5 | 0.492795 | 0.989814 | 1(Win) | true |
| simdjson (reflection) | 1930.9 | 0.0894576 | 3192.8ms | 53331 | 4890 | 2.71509e+06 | 26340.3 | 0.162381 | 1.28071 | 2(Loss) | true |
| Jsonifier (two-stage) | 1836.78 | 0.0751401 | 3407.81ms | 53331 | 4890 | 2.11689e+06 | 27690 | 0.0736385 | 1.34649 | 3(Loss) | true |
| Glaze | 1726.7 | 0.0925812 | 3470.73ms | 53331 | 4890 | 3.63649e+06 | 29455.3 | 0.0182971 | 1.43248 | 4(Loss) | true |
| simdjson (ondemand) | 1372.43 | 0.468724 | 4165.55ms | 53331 | 160 | 4.82765e+06 | 37058.8 | 0.255493 | 1.80262 | 5(Loss) | true |
