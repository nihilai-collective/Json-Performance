
----
### Random Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Random%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1029.49 | 1.26411 | 5507.42ms | 461466 | 40 | 1.16806e+09 | 427482 | 1.41786 | 1(Win) | true |
| Jsonifier (two-stage) | 979.653 | 0.170487 | 6128.76ms | 461466 | 30 | 1.75971e+07 | 449229 | 0.0893587 | 2(Loss) | true |
| simdjson (reflection) | 783.189 | 0.502339 | 7269.46ms | 461466 | 160 | 1.27485e+09 | 561918 | 0.0344653 | 3(Loss) | true |
| Glaze | 590.511 | 0.51737 | 8130.18ms | 461466 | 30 | 4.46013e+08 | 745267 | 0.894157 | 4(Loss) | true |
| simdjson (ondemand) | 572.984 | 0.302063 | 8842.66ms | 461466 | 80 | 4.30607e+08 | 768064 | 0.37722 | 5(Loss) | true |
