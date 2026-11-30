
----
### Github Events Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 15517.9 | 0.431719 | 489.087ms | 78778 | 1280 | 559184 | 4841.4 | 1.2591 | 1(Win) | true |
| Glaze | 3124.84 | 0.554032 | 2466.55ms | 78778 | 320 | 5.67774e+06 | 24042.4 | 1.14768 | 2(Loss) | true |
| simdjson (reflection) | 406.094 | 0.774843 | 5047.46ms | 78778 | 30 | 6.1646e+07 | 185003 | 0.285162 | 3(Loss) | true |
