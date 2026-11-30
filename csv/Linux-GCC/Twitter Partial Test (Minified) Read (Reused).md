
----
### Twitter Partial Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 9695.99 | 0.465343 | 4724.09ms | 466906 | 30 | 1.37007e+06 | 45923.7 | 0.339025 | 0.255176 | 1(Win) | true |
| Jsonifier | 9444.62 | 0.0778033 | 4795.48ms | 466906 | 4890 | 6.57953e+06 | 47146 | 0.510254 | 0.261964 | 2(Loss) | true |
| simdjson (ondemand) | 7924.43 | 0.234584 | 5696.18ms | 466906 | 640 | 1.11199e+07 | 56190.3 | 0.133731 | 0.312241 | 3(Loss) | true |
| simdjson (reflection) | 7664.8 | 0.150441 | 5868.11ms | 466906 | 640 | 4.88844e+06 | 58093.6 | 0.0590937 | 0.322764 | 4(Loss) | true |
| Glaze | 3078.56 | 0.339418 | 7565.25ms | 466906 | 30 | 7.2303e+06 | 144638 | 0.0526095 | 0.80405 | 5(Loss) | true |
