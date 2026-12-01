import yfinance as yf

# 1. Télécharger les données (ex: SPY de 2015 à aujourd'hui)
ticker = "SPY"
df = yf.download(ticker, start="2015-01-01", end="2026-11-30", interval="1d")

# 2. Aplatir les colonnes si yfinance retourne un MultiIndex
if hasattr(df.columns, "levels"):
    df.columns = df.columns.get_level_values(0)

# 3. Remettre la date comme une colonne normale et supprimer les lignes vides
df.reset_index(inplace=True)
df.dropna(inplace=True)

# 4. Exporter en CSV propre sans l'index numérique
df.to_csv("market_data.csv", index=False)
