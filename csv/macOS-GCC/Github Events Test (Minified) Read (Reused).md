
----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2094.33 | 1.35406 | 3176.63ms | 53331 | 80 | 8.65033e+06 | 24284.8 | 0.432957 | 1(Win) | true |
| Jsonifier (two-stage) | 1700.27 | 0.214937 | 3543.88ms | 53331 | 4890 | 2.02141e+07 | 29913.1 | 0.447452 | 2(Loss) | true |
| Glaze | 1662.65 | 0.271392 | 3827.21ms | 53331 | 4890 | 3.37023e+07 | 30589.9 | 0.186947 | 3(Loss) | true |
| simdjson (reflection) | 1555.78 | 0.224662 | 3994.98ms | 53331 | 40 | 215765 | 32691.2 | 0.130344 | 4(Loss) | true |
| simdjson (ondemand) | 1382.57 | 0.333658 | 4301.37ms | 53331 | 1280 | 1.9284e+07 | 36786.8 | 0.423678 | 5(Loss) | true |
