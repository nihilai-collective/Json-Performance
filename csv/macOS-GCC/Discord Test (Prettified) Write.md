
----
### Discord Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Discord%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15699.5 | 0.13762 | 581.746ms | 94370 | 4890 | 304347 | 5732.57 | 0.448006 | 1(Win) | true |
| Glaze | 2518.56 | 0.103097 | 3836.14ms | 94370 | 1280 | 1.73727e+06 | 35734 | 0.0784182 | 2(Loss) | true |
| simdjson (reflection) | 362.952 | 0.218454 | 6798.46ms | 94370 | 30 | 8.80261e+06 | 247962 | 0.144748 | 3(Loss) | true |
