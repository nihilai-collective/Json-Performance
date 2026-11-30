
----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 13862.1 | 0.272332 | 691.014ms | 94370 | 1280 | 400146 | 6492.4 | 0.459953 | 1(Win) | true |
| Glaze | 2186.41 | 0.206197 | 4134.54ms | 94370 | 2560 | 1.84421e+07 | 41162.6 | 1.27197 | 2(Loss) | true |
| simdjson (reflection) | 329.382 | 0.361066 | 6920.74ms | 94370 | 640 | 6.22906e+08 | 273234 | 0.723706 | 3(Loss) | true |
