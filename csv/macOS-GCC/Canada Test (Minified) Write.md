
----
### Canada Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 1970.18 | 1.03014 | 6460.63ms | 2090326 | 30 | 3.25935e+09 | 1.01183e+06 | 0.380586 | 1(Win) | true |
| Jsonifier | 1831.05 | 0.347152 | 7072.04ms | 2090326 | 320 | 4.57104e+09 | 1.08871e+06 | 2.52915 | 2(Loss) | true |
| Glaze | 1617.33 | 0.718439 | 7789.53ms | 2090234 | 30 | 2.35231e+09 | 1.23253e+06 | 0.19486 | 3(Loss) | true |
