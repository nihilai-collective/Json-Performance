
----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 11654 | 3.29731 | 18.9089ms | 1996 | 4890 | 141840 | 163.337 | 1.24702 | 1(Win) | true |
| simdjson (reflection) | 8768.01 | 3.93841 | 22.558ms | 1996 | 2560 | 187155 | 217.1 | 2.50236 | 2(Loss) | true |
| Glaze | 3170.44 | 1.62496 | 62.1279ms | 1996 | 2560 | 243673 | 600.4 | 0.133422 | 3(Loss) | true |
