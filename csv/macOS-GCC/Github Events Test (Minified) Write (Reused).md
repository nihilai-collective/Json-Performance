
----
### Github Events Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 17631.5 | 0.258715 | 320.914ms | 58581 | 2560 | 172035 | 3168.6 | 0.471165 | 1(Win) | true |
| simdjson (reflection) | 12700.6 | 0.368937 | 448.48ms | 58581 | 1280 | 337120 | 4398.8 | 0.308222 | 2(Loss) | true |
| Glaze | 4795.63 | 0.328931 | 1181.56ms | 58581 | 160 | 234938 | 11649.6 | 0.123457 | 3(Loss) | true |
