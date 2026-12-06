
----
### Discord Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2539.91 | 0.148133 | 2630.63ms | 56369 | 640 | 629110 | 21165.2 | 0.0397035 | 1(Win) | true |
| Glaze | 2044.2 | 0.312517 | 3159.25ms | 56369 | 160 | 1.08068e+06 | 26297.6 | 0.0121669 | 2(Loss) | true |
| Jsonifier (two-stage) | 1841.02 | 0.246026 | 3426.18ms | 56369 | 320 | 1.6515e+06 | 29200 | 0.158652 | 3(Loss) | true |
| simdjson (reflection) | 1327.38 | 0.231609 | 4591.43ms | 56369 | 30 | 263952 | 40499.2 | 0.0210748 | 4(Loss) | true |
| simdjson (ondemand) | 1225.51 | 0.420295 | 4993.65ms | 56369 | 40 | 1.35962e+06 | 43865.6 | 0.203844 | 5(Loss) | true |
