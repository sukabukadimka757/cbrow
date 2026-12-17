package com.cppbrowser.app;

import android.annotation.SuppressLint;
import android.graphics.Color;
import android.os.Bundle;
import android.util.TypedValue;
import android.view.Gravity;
import android.view.KeyEvent;
import android.view.View;
import android.view.inputmethod.EditorInfo;
import android.view.inputmethod.InputMethodManager;
import android.webkit.WebChromeClient;
import android.webkit.WebResourceRequest;
import android.webkit.WebSettings;
import android.webkit.WebView;
import android.webkit.WebViewClient;
import android.widget.Button;
import android.widget.EditText;
import android.widget.LinearLayout;
import android.widget.ProgressBar;

import androidx.activity.OnBackPressedCallback;
import androidx.appcompat.app.AppCompatActivity;

public class MainActivity extends AppCompatActivity {

    static {
        System.loadLibrary("cppbrowser_jni");
    }

    public native String nativeNormalizeUrl(String rawInput);
    public native String nativeGetHomeUrl();

    private WebView webView;
    private EditText urlBar;
    private ProgressBar progressBar;

    private int dp(int value) {
        return Math.round(TypedValue.applyDimension(
                TypedValue.COMPLEX_UNIT_DIP, value, getResources().getDisplayMetrics()));
    }

    private Button makeNavButton(String text) {
        Button btn = new Button(this);
        btn.setText(text);
        btn.setTextColor(Color.WHITE);
        btn.setBackgroundColor(Color.parseColor("#27272A"));
        btn.setPadding(dp(8), dp(4), dp(8), dp(4));
        btn.setMinWidth(0);
        btn.setMinimumWidth(dp(36));
        btn.setMinHeight(0);
        btn.setMinimumHeight(dp(38));
        LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.WRAP_CONTENT, dp(38));
        lp.setMargins(dp(2), 0, dp(2), 0);
        btn.setLayoutParams(lp);
        return btn;
    }

    @SuppressLint("SetJavaScriptEnabled")
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setFitsSystemWindows(true);
        root.setBackgroundColor(Color.parseColor("#18181B"));

        LinearLayout toolbar = new LinearLayout(this);
        toolbar.setOrientation(LinearLayout.HORIZONTAL);
        toolbar.setGravity(Gravity.CENTER_VERTICAL);
        toolbar.setPadding(dp(6), dp(6), dp(6), dp(6));
        toolbar.setBackgroundColor(Color.parseColor("#18181B"));

        Button backBtn = makeNavButton("<");
        Button fwdBtn = makeNavButton(">");
        Button reloadBtn = makeNavButton("R");
        Button goBtn = makeNavButton("Go");

        urlBar = new EditText(this);
        urlBar.setSingleLine(true);
        urlBar.setHint("URL или поиск...");
        urlBar.setHintTextColor(Color.parseColor("#A1A1AA"));
        urlBar.setTextColor(Color.WHITE);
        urlBar.setBackgroundColor(Color.parseColor("#09090B"));
        urlBar.setPadding(dp(10), dp(6), dp(10), dp(6));
        urlBar.setImeOptions(EditorInfo.IME_ACTION_GO);
        urlBar.setSelectAllOnFocus(true);
        LinearLayout.LayoutParams urlLp = new LinearLayout.LayoutParams(0, dp(38), 1f);
        urlLp.setMargins(dp(4), 0, dp(4), 0);
        urlBar.setLayoutParams(urlLp);

        toolbar.addView(backBtn);
        toolbar.addView(fwdBtn);
        toolbar.addView(reloadBtn);
        toolbar.addView(urlBar);
        toolbar.addView(goBtn);

        progressBar = new ProgressBar(this, null, android.R.attr.progressBarStyleHorizontal);
        progressBar.setMax(100);
        progressBar.setLayoutParams(new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT, dp(3)));
        progressBar.setVisibility(View.GONE);

        webView = new WebView(this);
        webView.setLayoutParams(new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT, 0, 1f));

        WebSettings settings = webView.getSettings();
        settings.setJavaScriptEnabled(true);
        settings.setDomStorageEnabled(true);
        settings.setBuiltInZoomControls(true);
        settings.setDisplayZoomControls(false);
        settings.setLoadWithOverviewMode(true);
        settings.setUseWideViewPort(true);

        webView.setWebViewClient(new WebViewClient() {
            @Override
            public boolean shouldOverrideUrlLoading(WebView view, WebResourceRequest request) {
                return false;
            }

            @Override
            public void onPageFinished(WebView view, String url) {
                if (!urlBar.hasFocus()) {
                    urlBar.setText(url);
                }
            }
        });

        webView.setWebChromeClient(new WebChromeClient() {
            @Override
            public void onProgressChanged(WebView view, int newProgress) {
                if (newProgress < 100) {
                    progressBar.setVisibility(View.VISIBLE);
                    progressBar.setProgress(newProgress);
                } else {
                    progressBar.setVisibility(View.GONE);
                }
            }
        });

        backBtn.setOnClickListener(v -> { if (webView.canGoBack()) webView.goBack(); });
        fwdBtn.setOnClickListener(v -> { if (webView.canGoForward()) webView.goForward(); });
        reloadBtn.setOnClickListener(v -> webView.reload());
        goBtn.setOnClickListener(v -> navigateFromInput());

        urlBar.setOnEditorActionListener((v, actionId, event) -> {
            if (actionId == EditorInfo.IME_ACTION_GO ||
                (event != null && event.getKeyCode() == KeyEvent.KEYCODE_ENTER
                        && event.getAction() == KeyEvent.ACTION_DOWN)) {
                navigateFromInput();
                return true;
            }
            return false;
        });

        root.addView(toolbar);
        root.addView(progressBar);
        root.addView(webView);
        setContentView(root);

        getOnBackPressedDispatcher().addCallback(this, new OnBackPressedCallback(true) {
            @Override
            public void handleOnBackPressed() {
                if (webView.canGoBack()) {
                    webView.goBack();
                } else {
                    finish();
                }
            }
        });

        String home = nativeGetHomeUrl();
        urlBar.setText(home);
        webView.loadUrl(home);
    }

    private void navigateFromInput() {
        String resolved = nativeNormalizeUrl(urlBar.getText().toString());
        urlBar.setText(resolved);
        urlBar.clearFocus();
        InputMethodManager imm = (InputMethodManager) getSystemService(INPUT_METHOD_SERVICE);
        if (imm != null) {
            imm.hideSoftInputFromWindow(urlBar.getWindowToken(), 0);
        }
        webView.loadUrl(resolved);
    }
}
