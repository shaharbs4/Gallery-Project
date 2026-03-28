#include "DatabaseAccess.h"

DatabaseAccess::DatabaseAccess(const std::string& dbFile)
    : m_db(nullptr), m_dbFile(dbFile)
{
}

DatabaseAccess::~DatabaseAccess()
{
    close();
}

bool DatabaseAccess::open()
{
    if (sqlite3_open(m_dbFile.c_str(), &m_db) != SQLITE_OK)
    {
        std::cout << "Failed to open database!" << std::endl;
        return false;
    }

	sqlite3_exec(m_db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);// Enable foreign key constraints

    const char* createUsers =
        "CREATE TABLE IF NOT EXISTS USERS ("
        "ID INTEGER PRIMARY KEY NOT NULL,"
        "NAME TEXT NOT NULL);";

    const char* createAlbums =
        "CREATE TABLE IF NOT EXISTS ALBUMS ("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
        "NAME TEXT NOT NULL,"
        "CREATION_DATE TEXT NOT NULL,"
        "USER_ID INTEGER NOT NULL,"
        "FOREIGN KEY(USER_ID) REFERENCES USERS(ID) ON DELETE CASCADE);";

    const char* createPictures =
        "CREATE TABLE IF NOT EXISTS PICTURES ("
        "ID INTEGER PRIMARY KEY NOT NULL,"
        "NAME TEXT NOT NULL,"
        "LOCATION TEXT NOT NULL,"
        "CREATION_DATE TEXT NOT NULL,"
        "ALBUM_ID INTEGER NOT NULL,"
        "FOREIGN KEY(ALBUM_ID) REFERENCES ALBUMS(ID) ON DELETE CASCADE);";

    const char* createTags =
        "CREATE TABLE IF NOT EXISTS TAGS ("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
        "PICTURE_ID INTEGER NOT NULL,"
        "USER_ID INTEGER NOT NULL,"
        "FOREIGN KEY(PICTURE_ID) REFERENCES PICTURES(ID) ON DELETE CASCADE,"
        "FOREIGN KEY(USER_ID) REFERENCES USERS(ID) ON DELETE CASCADE);";

    char* errMsg = nullptr;

    sqlite3_exec(m_db, createUsers, nullptr, nullptr, &errMsg);
    sqlite3_exec(m_db, createAlbums, nullptr, nullptr, &errMsg);
    sqlite3_exec(m_db, createPictures, nullptr, nullptr, &errMsg);
    sqlite3_exec(m_db, createTags, nullptr, nullptr, &errMsg);

    if (errMsg)
    {
        std::cout << "SQL error: " << errMsg << std::endl;
    }

    return true;
}

void DatabaseAccess::close()
{
    if (m_db)
    {
        sqlite3_close(m_db);
        m_db = nullptr;
    }
}

void DatabaseAccess::clear()
{
    char* errMsg = nullptr;
    sqlite3_exec(m_db, "DELETE FROM TAGS;", nullptr, nullptr, &errMsg);
    sqlite3_exec(m_db, "DELETE FROM PICTURES;", nullptr, nullptr, &errMsg);
    sqlite3_exec(m_db, "DELETE FROM ALBUMS;", nullptr, nullptr, &errMsg);
    sqlite3_exec(m_db, "DELETE FROM USERS;", nullptr, nullptr, &errMsg);
    if (errMsg)
    {
        std::cout << "SQL error: " << errMsg << std::endl;
    }
}

const std::list<Album> DatabaseAccess::getAlbums()
{
    return {};
}

const std::list<Album> DatabaseAccess::getAlbumsOfUser(const User&)
{
    return {};
}

void DatabaseAccess::createAlbum(const Album&)
{
}

void DatabaseAccess::deleteAlbum(const std::string&, int)
{
}

bool DatabaseAccess::doesAlbumExists(const std::string&, int)
{
    return false;
}

Album DatabaseAccess::openAlbum(const std::string&)
{
    throw std::runtime_error("openAlbum not implemented yet");
}

void DatabaseAccess::closeAlbum(Album&)
{
}

void DatabaseAccess::printAlbums()
{
    std::cout << "printAlbums not implemented\n";
}

// ==================== Pictures =========================
void DatabaseAccess::addPictureToAlbumByName(const std::string&, const Picture&)
{
}

void DatabaseAccess::removePictureFromAlbumByName(const std::string&, const std::string&)
{
}

void DatabaseAccess::tagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId)
{
    std::string sql =
        "INSERT INTO TAGS (PICTURE_ID, USER_ID) "
        "SELECT P.ID, " + std::to_string(userId) + " "
        "FROM PICTURES P "
        "JOIN ALBUMS A ON P.ALBUM_ID = A.ID "
        "WHERE P.NAME = '" + pictureName + "' "
        "AND A.NAME = '" + albumName + "';";

    char* errMsg = nullptr;
    sqlite3_exec(m_db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (errMsg)
    {
        std::cout << "SQL error: " << errMsg << std::endl;
    }
}

void DatabaseAccess::untagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId)
{
    std::string sql =
        "DELETE FROM TAGS WHERE USER_ID = " + std::to_string(userId) +
        " AND PICTURE_ID = ("
        "SELECT P.ID FROM PICTURES P "
        "JOIN ALBUMS A ON P.ALBUM_ID = A.ID "
        "WHERE P.NAME = '" + pictureName + "' "
        "AND A.NAME = '" + albumName + "');";

    char* errMsg = nullptr;
    sqlite3_exec(m_db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (errMsg)
    {
        std::cout << "SQL error: " << errMsg << std::endl;
    }
}

// ==================== Users ============================
void DatabaseAccess::printUsers()
{
    std::cout << "printUsers not implemented\n";
}

User DatabaseAccess::getUser(int)
{
    throw std::runtime_error("getUser not implemented yet");
}

void DatabaseAccess::createUser(User& user)
{
    std::string sql = "INSERT INTO USERS (ID, NAME) VALUES (" + std::to_string(user.getId()) + ", '" + user.getName() + "'); ";

    char* errMsg = nullptr;
    sqlite3_exec(m_db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (errMsg)
    {
        std::cout << "SQL error: " << errMsg << std::endl;
    }
}

void DatabaseAccess::deleteUser(const User& user)
{
    std::string sql = "DELETE FROM USERS WHERE ID = " + std::to_string(user.getId()) + ";";

    char* errMsg = nullptr;
    sqlite3_exec(m_db, sql.c_str(), nullptr, nullptr, &errMsg);
    if (errMsg)
    {
        std::cout << "SQL error: " << errMsg << std::endl;
    }
}

bool DatabaseAccess::doesUserExists(int)
{
    return false;
}

// ==================== Statistics ========================
int DatabaseAccess::countAlbumsOwnedOfUser(const User&)
{
    return 0;
}

int DatabaseAccess::countAlbumsTaggedOfUser(const User&)
{
    return 0;
}

int DatabaseAccess::countTagsOfUser(const User&)
{
    return 0;
}

float DatabaseAccess::averageTagsPerAlbumOfUser(const User&)
{
    return 0.0f;
}

// ==================== Queries ===========================
User DatabaseAccess::getTopTaggedUser()
{
    throw std::runtime_error("getTopTaggedUser not implemented yet");
}

Picture DatabaseAccess::getTopTaggedPicture()
{
    throw std::runtime_error("getTopTaggedPicture not implemented yet");
}

std::list<Picture> DatabaseAccess::getTaggedPicturesOfUser(const User&)
{
    return {};
}
