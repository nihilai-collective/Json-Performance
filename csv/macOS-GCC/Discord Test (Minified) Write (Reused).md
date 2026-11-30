
----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 10894.8 | 0.375813 | 519.233ms | 56369 | 4890 | 1.68149e+06 | 4934.26 | 0.549305 | 1(Win) | true |
| simdjson (reflection) | 10412.8 | 1.48634 | 562.011ms | 56369 | 30 | 176646 | 5162.67 | 1.30506 | 2(Loss) | true |
| Glaze | 2908.51 | 0.362544 | 1881.66ms | 56369 | 2560 | 1.14948e+07 | 18482.9 | 0.508683 | 3(Loss) | true |
