
----
### Github Events Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Github%20Events%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2139.37 | 0.838125 | 3547.07ms | 65103 | 160 | 9.46599e+06 | 29021.1 | 0.815052 | 1(Win) | true |
| Jsonifier (two-stage) | 2049.41 | 0.253799 | 3661.39ms | 65103 | 4890 | 2.89091e+07 | 30295.1 | 0.373492 | 2(Loss) | true |
| Glaze | 1896.07 | 0.387261 | 3816.47ms | 65103 | 2560 | 4.11663e+07 | 32745.1 | 2.33348 | 3(Loss) | true |
| simdjson (ondemand) | 1119.84 | 0.258849 | 6431.89ms | 65103 | 2560 | 5.27256e+07 | 55442.6 | 1.55976 | 4(Loss) | true |
