
----
### Marine IK Reverse Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 7513.95 | 0.867866 | 8012.13ms | 10018896 | 40 | 4.87156e+09 | 1.2716e+06 | 1.06559 | 1(Win) | true |
| Glaze | 3306.42 | 0.568534 | 9775.03ms | 9930228 | 80 | 2.12131e+10 | 2.86419e+06 | 0.686164 | 2(Loss) | true |
| simdjson (reflection) | 289.819 | 0.724484 | 10081.7ms | 10018896 | 30 | 1.71145e+12 | 3.2968e+07 | 2.28557 | 3(Loss) | true |
